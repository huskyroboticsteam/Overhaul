#include "../include/rover/Controller.h"

Controller::Controller() : Node("controller_node") {
  // Move to some sort of constants file
  static const std::array<std::string, 4> joints = {"armBase", "shoulder", "elbow", "forearm"};
  std::for_each(joints.begin(), joints.end(),
    [&](auto joint){ createPowerSubscriber(joint); }
  );

  // Create motor power publishers
  std::for_each(jointMotorMap.begin(), jointMotorMap.end(),
    [&](std::pair<std::string, std::string> pair){
      createMotorPowerPublisher(pair.second);
    }
  );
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

void Controller::createMotorPowerPublisher(std::string motor) {
  if (this->motor_pub_map_.find(motor) == this->motor_pub_map_.end()) {
    this->motor_pub_map_.emplace(motor,
      this->create_publisher<std_msgs::msg::Float32>(
        "/board/" + motor + "/power", rclcpp::QoS(rclcpp::KeepAll())
      )
    );
  }
}

void Controller::handlePowerUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const {
  if (auto it = jointMotorMap.find(joint); it != jointMotorMap.end()) {
    std::string motor = it->second;

    auto pub_it = this->motor_pub_map_.find(motor);
    if (pub_it != this->motor_pub_map_.end()) {
      auto pub = std::dynamic_pointer_cast<rclcpp::Publisher<std_msgs::msg::Float32>>(pub_it->second);
      pub->publish(*msg);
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