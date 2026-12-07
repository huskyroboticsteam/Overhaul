#include "../include/rover/DiffWristController.h"

DiffWristController::DiffWristController() : Node("diff_wrist_controller_node") {
  this->pitch_ = 0;
  this->roll_ = 0;

  this->pitch_sub_ = this->create_subscription<std_msgs::msg::Float32>(
    "/joint/wristPitch/power", rclcpp::QoS(rclcpp::KeepAll()), std::bind(
      &DiffWristController::handlePitchUpdate, this, std::placeholders::_1
    )
  );

  this->roll_sub_ = this->create_subscription<std_msgs::msg::Float32>(
    "/joint/wristRoll/power", rclcpp::QoS(rclcpp::KeepAll()), std::bind(
      &DiffWristController::handleRollUpdate, this, std::placeholders::_1
    )
  );

  this->left_pub_ = this->create_publisher<std_msgs::msg::Float32>(
    "board/wristLeft/power", rclcpp::QoS(rclcpp::KeepAll())
  );

  this->right_pub_ = this->create_publisher<std_msgs::msg::Float32>(
    "board/wristRight/power", rclcpp::QoS(rclcpp::KeepAll())
  );
}

void DiffWristController::handlePitchUpdate(const std_msgs::msg::Float32::SharedPtr msg) {
  this->pitch_ = msg->data;
  publishUpdatedPower();
}

void DiffWristController::handleRollUpdate(const std_msgs::msg::Float32::SharedPtr msg) {
  this->roll_ = msg->data;
  publishUpdatedPower();
}

void DiffWristController::publishUpdatedPower() {
  float left = this->pitch_ * jointToMotorTransform[0][0] + this->roll_ * jointToMotorTransform[0][1];
  float right = this->pitch_ * jointToMotorTransform[1][0] + this->roll_ * jointToMotorTransform[1][1];

  this->left_pub_->publish(std_msgs::build<std_msgs::msg::Float32>().data(left));
  this->right_pub_->publish(std_msgs::build<std_msgs::msg::Float32>().data(right));
}

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DiffWristController>());
  rclcpp::shutdown();
  return 0;
}