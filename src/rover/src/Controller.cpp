#include "../include/rover/Controller.h"

using namespace mc;

Controller::Controller() : Node("controller_node") {
  // Move to some sort of constants file

  // For good code quality this portion of the code honestly could be exported to be some sort of xml we parse on 
  // init, or part of the ros launch script however were going to do it like tihs for now
  static const std::array<std::string, 12> joints = {"armBase", 
                                                    "shoulder", 
                                                    "elbow", 
                                                    "forearm", 
                                                    "swerve_bl", 
                                                    "drive_bl",
                                                    "swerve_br", 
                                                    "drive_br",
                                                    "swerve_fl", 
                                                    "drive_fl",
                                                    "swerve_fr", 
                                                    "drive_fr"};

  static const std::array<std::string, 1> positional_joints = {"swerve_bl"};
  std::for_each(joints.begin(), joints.end(),
    [&](const auto& joint){ createPowerSubscriber(joint); }
  );

  this->createPositionSubscriber("swerve_bl");
  this->createPositionSubscriber("swerve_br");
  this->createPositionSubscriber("swerve_fl");
  this->createPositionSubscriber("swerve_fr");

  // Create motor power publishers
  std::for_each(jointMotorMap.begin(), jointMotorMap.end(),
    [&](const std::pair<std::string, std::string>& pair){
      createMotorPowerPublisher(pair.second);
    }
  );

  this->createMotorPositionPublisher("swerve_bl");
  this->createMotorPositionPublisher("swerve_br");
  this->createMotorPositionPublisher("swerve_fl");
  this->createMotorPositionPublisher("swerve_fr");
}

void Controller::createPowerSubscriber(std::string joint) {
  // Need to cast to function to make ROS happy...
  std::function<void(std_msgs::msg::Float32::SharedPtr)> callback = std::bind(
    &Controller::handlePowerUpdate, this, std::placeholders::_1, joint
  );

  this->joint_subs_.emplace(this->create_subscription<std_msgs::msg::Float32>(
    "/joint/" + joint + "/power", rclcpp::QoS(rclcpp::KeepAll()), callback
  ));
}

// For the time being joint power request will come throught the positional subcriber
// It does make sense for both types to be supported with a mode however having the power
// topic that consist of purely a "float" in conjuctino with power request doesn't 
// TODO remove float version
void Controller::createPositionSubscriber(std::string joint) {
  // Need to cast to function to make ROS happy...
  std::function<void(mc::msg::JointPowerRequest::SharedPtr)> callback = std::bind(
    &Controller::handlePositionUpdate, this, std::placeholders::_1, joint
  );

  this->joint_subs_.emplace(this->create_subscription<mc::msg::JointPowerRequest>(
    "/joint/" + joint + "/position", rclcpp::QoS(rclcpp::KeepAll()), callback
  ));
}

void Controller::createMotorPowerPublisher(std::string motor) {
  if (this->motor_pow_pub_map_.find(motor) == this->motor_pow_pub_map_.end()) {
    this->motor_pow_pub_map_.emplace(motor,
      this->create_publisher<std_msgs::msg::Float32>(
        "/board/" + motor + "/power", rclcpp::QoS(rclcpp::KeepAll())
      )
    );
  }
}

void Controller::createMotorPositionPublisher(std::string motor) {
  if (this->motor_pos_pub_map_.find(motor) == this->motor_pos_pub_map_.end()) {
    this->motor_pos_pub_map_.emplace(motor,
      this->create_publisher<std_msgs::msg::Float32>(
        "/board/" + motor + "/position", rclcpp::QoS(rclcpp::KeepAll())
      )
    );
  }
}

void Controller::handlePowerUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const {
  if (auto it = jointMotorMap.find(joint); it != jointMotorMap.end()) {
    std::string motor = it->second;

    auto pub_it = this->motor_pow_pub_map_.find(motor);
    if (pub_it != this->motor_pow_pub_map_.end()) {
      auto pub = std::dynamic_pointer_cast<rclcpp::Publisher<std_msgs::msg::Float32>>(pub_it->second);
      pub->publish(*msg);
    } else {
      RCLCPP_WARN(this->get_logger(), "No publisher for motor %s!", motor.c_str());
    }
  } else {
    RCLCPP_WARN(this->get_logger(), "No defined control for joint %s!", joint.c_str());
  }
}

void Controller::handlePositionUpdate(const mc::msg::JointPowerRequest::SharedPtr msg, std::string joint) const {
  if (auto it = jointMotorMap.find(joint); it != jointMotorMap.end()) {
    std::string motor = it->second;

    // 1 -> velocity control
    // 2 -> positional control
    uint8_t mode = msg->mode;
    float_t power = msg->power;

    const std::unordered_map<std::string, rclcpp::PublisherBase::SharedPtr>& map = 
      mode == 2 ? this->motor_pos_pub_map_ : this->motor_pow_pub_map_;

    auto pub_it = map.find(motor);
    if (pub_it != map.end()) {
      auto pub = std::dynamic_pointer_cast<rclcpp::Publisher<std_msgs::msg::Float32>>(pub_it->second);
      std_msgs::msg::Float32 new_msg;
      new_msg.data = power;
      pub->publish(new_msg);
    } else {
      RCLCPP_WARN(this->get_logger(), "No publisher for motor %s!", motor.c_str());
    }

  } else {
    RCLCPP_WARN(this->get_logger(), "No defined control for joint %s!", joint.c_str());
  }
}



int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Controller>());
  rclcpp::shutdown();
  return 0;
}