#pragma once

#include <std_msgs/msg/float32.hpp>

#include <rclcpp/rclcpp.hpp>

const auto jointMotorMap = std::unordered_map<std::string, std::string>({
  {"armBase", "armBase"},
  {"shoulder", "shoulder"},
  {"elbow", "elbow"},
  {"forearm", "forearm"},
  {"hand", "hand"},
  {"swerve_bl", "swerve_bl"},
  {"drive_bl", "drive_bl"},
});

class Controller : public rclcpp::Node {
public:
  Controller();

  void handlePowerUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const;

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

  void handlePowerUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const;
  void handlePositionUpdate(const std_msgs::msg::Float32::SharedPtr msg, std::string joint) const;
};