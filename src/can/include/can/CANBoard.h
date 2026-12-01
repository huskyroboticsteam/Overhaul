#pragma once

#include "CAN.h"

#include <std_msgs/msg/float32.hpp>

namespace can {

class CANBoard : public rclcpp::Node {
public:
  CANBoard();

private:
  std::string id_;
  CANDevice_t can_device_;
  can::msg::CANDevice ros_device_;

  std::mutex mutex_;
  float input_vel_;

  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr power_sub_;
  rclcpp::Publisher<can::msg::CANPacket>::SharedPtr can_pub_;

  // std::thread power_repeat_thread_;
  rclcpp::TimerBase::SharedPtr timer_;

  void setPower(const std_msgs::msg::Float32::SharedPtr msg);
  void setVelocity(float velocity);

  void setState(uint32_t state);

  void sendVelocity();
};

} // namespace can