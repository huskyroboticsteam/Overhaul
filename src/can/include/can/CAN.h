#pragma once

extern "C" {
#include <CAN26.h>
}

#include <can/msg/can_device.hpp>
#include <can/msg/can_packet.hpp>

#include <rclcpp/rclcpp.hpp>

// Keeping these IDs here because they are not defined in CAN26
#define CAN_UUID_BLDC_BACK_DRIVE_LEFT    ((CANDeviceUUID_t)0x30)
#define CAN_UUID_BLDC_BACK_SWERVE_LEFT   ((CANDeviceUUID_t)0x31)

/**
 * @namespace can
 * @brief Utilities for interacting with CAN devices.
 */
namespace can {

static const CANDevice_t JETSON_DEVICE = {0, 0, 0, CAN_UUID_JETSON};

static const std::unordered_map<std::string, CANDevice_t> boardDeviceMap = {
  {"armBase", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_BASE}},
  {"shoulder", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_SHOULDER}},
  {"elbow", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_ELBOW}},
  {"forearm", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_FOREARM}},
  {"wristLeft", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_WRIST_LEFT}},
  {"wristRight", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_WRIST_RIGHT}},
  {"hand", CANDevice_t{0, 1, 0, CAN_UUID_HAND}},
  {"drive_bl",  CANDevice_t{0, 1, 0, CAN_UUID_BLDC_BACK_DRIVE_LEFT}},  // TO-DO should peripheral be 1?
  {"swerve_bl", CANDevice_t{0, 1, 0, CAN_UUID_BLDC_BACK_SWERVE_LEFT}},
};

static const std::unordered_map<CANDeviceUUID_t, float> deviceVelocityMap = {
  {CAN_UUID_BLDC_BASE, 10.0f}
};

/**
 * @brief Creates the CAN Socket
 *
 * @param can_name name of the CAN interface
 * @param logger optional, logger for errors
 * @param device optional, will enable reception if provided
 *
 * @return a file descriptor, or -1 on failure
 */
int createCANSocket(std::string can_name, std::optional<rclcpp::Logger> logger, std::optional<CANDevice_t> device);

can::msg::CANDevice can2ros_device(CANDevice_t device);
CANDevice_t ros2can_device(can::msg::CANDevice device);

can::msg::CANPacket can2ros_packet(CANPacket_t packet);
CANPacket_t ros2can_packet(can::msg::CANPacket packet);

can::msg::CANPacket createMotorVelocityPacket(CANDevice_t device, float vel);
can::msg::CANPacket createMotorPositionPacket(CANDevice_t device, float vel);

}  // namespace can