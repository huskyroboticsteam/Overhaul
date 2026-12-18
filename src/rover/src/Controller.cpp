#include "../include/rover/Controller.h"
#include <mc/msg/joint_power_request.hpp>

using namespace mc;

Controller::Controller() : Node("controller_node") {
  // Move to some sort of constants file
  static const std::array<std::string, 6> joints = {"armBase", "shoulder", "elbow", "forearm", "swerve_bl", "drive_bl"};
  std::for_each(joints.begin(), joints.end(),
    [&](const auto& joint){ createPowerSubscriber(joint); }
  );

  this->createPositionSubscriber("swerve_bl");

  // Create motor power publishers
  std::for_each(jointMotorMap.begin(), jointMotorMap.end(),
    [&](const std::pair<std::string, std::string>& pair){
      createMotorPowerPublisher(pair.second);
    }
  );

  this->createMotorPositionPublisher("swerve_bl");
}

void Controller::createPowerSubscriber(std::string joint) {
  // Need to cast to function to make ROS happy...
  std::function<void(mc::msg::JointPowerRequest::SharedPtr)> callback = std::bind(
    &Controller::handlePowerUpdate, std::placeholders::_1, joint, this
  );

  this->joint_subs_.emplace(this->create_subscription<std_msgs::msg::Float32>(
    "/joint/" + joint + "/power", rclcpp::QoS(rclcpp::KeepAll()), callback
  ));
}

// Change this to create joint subscriber, it should instead just subscribe to both join pos and vel automatically
// leave power udpate same cause like it works
void Controller::createPositionSubscriber(std::string joint) {
  // Need to cast to function to make ROS happy...
  std::function<void(mc::msg::power_request::SharedPtr)> callback = std::bind(
    &Controller::handlePositionUpdate, std::placeholders::_1, joint, this
  );

  this->joint_subs_.emplace(this->create_subscription<std_msgs::msg::Float32>(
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

void Controller::handlePositionUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const {
  if (auto it = jointMotorMap.find(joint); it != jointMotorMap.end()) {
    std::string motor = it->second;

    auto pub_it = this->motor_pos_pub_map_.find(motor);
    if (pub_it != this->motor_pos_pub_map_.end()) {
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