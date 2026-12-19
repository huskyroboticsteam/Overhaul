#pragma once

#include "CAN.h"

#include <std_msgs/msg/float32.hpp>

namespace can {

constexpr uint16_t VEL = 0x1;
constexpr uint16_t POS = 0x2;

class CANBoard : public rclcpp::Node {
public:
  CANBoard();

private:
  std::string id_;
  u_int16_t control_;
  CANDevice_t can_device_;
  can::msg::CANDevice ros_device_;
  u_int16_t curr_mode_;                 // Defined whether in vel or pos control currently

  std::mutex mutex_;
  float input_vel_;

  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr power_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr position_sub_;

  rclcpp::Publisher<can::msg::CANPacket>::SharedPtr can_pub_;

  // std::thread power_repeat_thread_;
  rclcpp::TimerBase::SharedPtr timer_;

  void setInputMode(uint16_t control_type, u_int16_t input_type);
  void setPower(const std_msgs::msg::Float32::SharedPtr msg);
  void setVelocity(float velocity);

  void setPosition(const std_msgs::msg::Float32::SharedPtr msg);

  void setState(uint32_t state);

  void controllerPeriodicUpdate();
};

} // namespace can