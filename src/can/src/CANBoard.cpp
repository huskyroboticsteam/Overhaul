#include "../include/can/CANBoard.h"

namespace can {

CANBoard::CANBoard() : Node("CAN_board_node"), curr_mode_(1), input_vel_(0.0f) {
  auto id_desc = rcl_interfaces::msg::ParameterDescriptor{};
  id_desc.description = "Specifies the name/ID of the CANBoard";
  this->declare_parameter("ID", "", id_desc);
  this->id_ = this->get_parameter("ID").as_string();

  auto control_desc = rcl_interfaces::msg::ParameterDescriptor{};
  control_desc.description = "Specifies the control scheme supported by the CANBoard";
  this->declare_parameter("control_scheme", VEL, control_desc);
  this->control_ = this->get_parameter("control_scheme").as_int();

  auto it = can::boardDeviceMap.find(this->id_);
  if (it != can::boardDeviceMap.end()) {
    this->can_device_ = it->second;
    // this->ros_device_ = can2ros_device(it->second);
  } else {
    std::__throw_runtime_error(("No device associated with " + this->id_ + "!").c_str());
  }

  this->timer_ = this->create_wall_timer(std::chrono::milliseconds(333), std::bind(&CANBoard::controllerPeriodicUpdate, this));

  if (this->control_ & VEL) {
    this->power_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "/board/" + this->id_ + "/power", rclcpp::QoS(rclcpp::KeepAll()),
      std::bind(&CANBoard::setPower, this, std::placeholders::_1)
    );
  } else {
    this->power_sub_ = nullptr;
  }

  if (this->control_ & POS) {
    this->position_sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "/board/" + this->id_ + "/position", rclcpp::QoS(rclcpp::KeepAll()),
      std::bind(&CANBoard::setPosition, this, std::placeholders::_1)
    );
  } else {
    this->position_sub_ = nullptr;
  }

  this->can_pub_ = this->create_publisher<can::msg::CANPacket>("/can/tx", rclcpp::QoS(rclcpp::KeepAll()));
}

void CANBoard::setInputMode(uint16_t control_type, uint16_t input_type) {
  // ODrive setup
  CANPacket_t p = CANMotorPacket_BLDC_SetInputMode(can::JETSON_DEVICE, this->can_device_, control_type, input_type);
  this->can_pub_->publish(can::can2ros_packet(p));
}

void CANBoard::setPower(const std_msgs::msg::Float32::SharedPtr msg) {
  // change mode first
  this->curr_mode_ = 0x1;
  if (msg->data != 0.0f) {
    auto it = can::deviceVelocityMap.find(this->can_device_.deviceUUID);
    if (it == can::deviceVelocityMap.end()) {
      RCLCPP_WARN(this->get_logger(), "No velocity map for board %s! Ignoring..", this->id_.c_str());
      return;
    }

    this->setVelocity(msg->data * it->second);
  } else {
    this->setState(BLDC_AXIS_IDLE);

    can::msg::CANPacket p = createMotorVelocityPacket(
      this->can_device_, 0.0f
    );

    this->can_pub_->publish(p);
    this->setVelocity(0.0f);
  }
}

// In theory as soon as we enter positional control there is no idle
void CANBoard::setPosition(const std_msgs::msg::Float32::SharedPtr msg) {
    std::unique_lock lock(this->mutex_);

    float_t position = msg->data;

    this->curr_mode_ = 0x2;
    this->input_vel_ = position;

    this->setInputMode(BLDC_POSITION_CONTROL, BLDC_VEL_RAMP_INPUT);

    can::msg::CANPacket p = createMotorPositionPacket(
      this->can_device_, position
    );

    this->can_pub_->publish(p);
}

void CANBoard::setState(uint32_t state) {
  CANPacket_t p = CANMotorPacket_BLDC_SetAxisState(can::JETSON_DEVICE, this->can_device_, state);
  this->can_pub_->publish(can2ros_packet(p));
}

void CANBoard::setVelocity(float velocity) {
  std::unique_lock lock(this->mutex_);
  this->input_vel_ = velocity;
}

void CANBoard::controllerPeriodicUpdate() {
  // Is there watchdog on the velocity setting here? why do we need to spam set input mode
  // If we are in position control don't set velcoity
  std::unique_lock lock(this->mutex_, std::defer_lock);

  if (lock.try_lock()) {
    if (this->curr_mode_ == 0x1) {
      this->setInputMode(BLDC_VELOCITY_CONTROL, BLDC_VEL_RAMP_INPUT);
      if (this->input_vel_ != 0.0f) {
        this->setState(BLDC_AXIS_CLOSED_LOOP_CONTROL);

        can::msg::CANPacket packet = createMotorVelocityPacket(
          this->can_device_, this->input_vel_
        );

        this->can_pub_->publish(packet);
      }
    } else if (this->curr_mode_ == 0x2) {
      this->setInputMode(BLDC_POSITION_CONTROL, BLDC_VEL_RAMP_INPUT);
    }
  }
}

} // namespace can

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<can::CANBoard>());
  rclcpp::shutdown();
  return 0;
}