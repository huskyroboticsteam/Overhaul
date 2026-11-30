#include "../include/can/CANBoard.h"

namespace can {

CANBoard::CANBoard() : Node("CANBoard"), input_vel_(0.0f) {
  auto id_desc = rcl_interfaces::msg::ParameterDescriptor{};
  id_desc.description = "Specifies the name/ID of the CANBoard";
  this->declare_parameter("ID", "", id_desc);
  this->id_ = this->get_parameter("ID").as_string();

  auto it = can::boardDeviceMap.find(this->id_);
  if (it != can::boardDeviceMap.end()) {
    this->can_device_ = it->second;
    // this->ros_device_ = can2ros_device(it->second);
  } else {
    std::__throw_runtime_error(("No device associated with " + this->id_ + "!").c_str());
  }

  this->timer_ = this->create_wall_timer(std::chrono::milliseconds(333), std::bind(&CANBoard::sendVelocity, this));

  this->power_sub_ = this->create_subscription<std_msgs::msg::Float32>(
    "/board/" + this->id_ + "/power", rclcpp::QoS(rclcpp::KeepAll()),
    std::bind(&CANBoard::setPower, this, std::placeholders::_1)
  );

  this->can_pub_ = this->create_publisher<can::msg::CANPacket>("/can/tx", rclcpp::QoS(rclcpp::KeepAll()));
}

void CANBoard::setPower(const std_msgs::msg::Float32::SharedPtr msg) {
  auto it = can::deviceVelocityMap.find(this->can_device_.deviceUUID);
  if (it != can::deviceVelocityMap.end()) {
    std::unique_lock lock(this->mutex_);
    // messy
    if (this->input_vel_ != 0.0f && msg->data == 0.0f) {
      can::msg::CANPacket packet = createMotorVelocityPacket(
        this->can_device_, 0.0f
      );

      this->can_pub_->publish(packet);
    }

    this->input_vel_ = msg->data * it->second;
  }
}

void CANBoard::setVelocity(float velocity) {
  std::unique_lock lock(this->mutex_);
  this->input_vel_ = velocity;
}

void CANBoard::sendVelocity() {
  std::unique_lock lock(this->mutex_, std::defer_lock);
  if (lock.try_lock()) {
    if (this->input_vel_ != 0.0f) {
      can::msg::CANPacket packet = createMotorVelocityPacket(
        this->can_device_, this->input_vel_
      );

      this->can_pub_->publish(packet);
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