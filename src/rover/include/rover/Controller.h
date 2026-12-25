#pragma once

#include <std_msgs/msg/float32.hpp>
#include <mc/msg/joint_power_request.hpp>

#include <rclcpp/rclcpp.hpp>

const auto jointMotorMap = std::unordered_map<std::string, std::string>({
  {"armBase", "armBase"},
  {"shoulder", "shoulder"},
  {"elbow", "elbow"},
  {"forearm", "forearm"},
  {"hand", "hand"},
  {"swerve_bl", "swerve_bl"},
  {"swerve_br", "swerve_br"},
  {"swerve_fl", "swerve_fl"},
  {"swerve_fr", "swerve_fr"},
  {"drive_bl", "drive_bl"},
  {"drive_br", "drive_br"},
  {"drive_fl", "drive_fl"},
  {"drive_fr", "drive_fr"},
});

class Controller : public rclcpp::Node {
public:
  Controller();

  void handlePowerUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const;
  void handlePositionUpdate(const mc::msg::JointPowerRequest::SharedPtr msg, std::string joint) const;

private:
  std::unordered_set<rclcpp::SubscriptionBase::SharedPtr> joint_subs_;
  void createPowerSubscriber(std::string joint);
  void createPositionSubscriber(std::string joint);

  // Frozen bugging, not sure why
  // std::unordered_map<frozen::string, rclcpp::PublisherBase::SharedPtr> motor_pub_map_;
  std::unordered_map<std::string, rclcpp::PublisherBase::SharedPtr> motor_pow_pub_map_;
  std::unordered_map<std::string, rclcpp::PublisherBase::SharedPtr> motor_pos_pub_map_;

  void createMotorPowerPublisher(std::string motor);
  void createMotorPositionPublisher(std::string motor);
};