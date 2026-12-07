#pragma once

#include <std_msgs/msg/float32.hpp>

#include <rclcpp/rclcpp.hpp>

static const float jointToMotorTransform[2][2] = {{1, -1}, {1, 1}};
static const float motorToJointTransform[2][2] = {{0.5, 0.5}, {-0.5, 0.5}};

class DiffWristController : public rclcpp::Node {
public:
  DiffWristController();
private:
  float pitch_;
  float roll_;

  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr pitch_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr roll_sub_;

  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr left_pub_;
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr right_pub_;

  void handlePitchUpdate(const std_msgs::msg::Float32::SharedPtr msg);
  void handleRollUpdate(const std_msgs::msg::Float32::SharedPtr msg);

  void publishUpdatedPower();
};