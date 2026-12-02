#include "../include/mc/MissionControlBridge.h"

#include <can/msg/can_device.hpp>
#include <nlohmann/json.hpp>
#include <rclcpp/rclcpp.hpp>

namespace mc {

MissionControlBridge::MissionControlBridge() : Node("mc_node"), server_() {
  // declare params
  // The name of this server. This is used only for logging purposes.
  // this->declare_parameter<std::string>("server_name", "mc_bridge");
  // The local port to bind to. This is not validated until start() is called.
  this->declare_parameter<uint16_t>("port", 3001);

  // this->server_name_ = this->get_parameter("server_name").as_string();
  this->port_ = this->get_parameter("port").get_value<uint16_t>();

  // disable websocket logging
  this->server_.set_access_channels(websocketpp::log::alevel::none);
  this->server_.set_error_channels(websocketpp::log::elevel::none);
  this->server_.set_reuse_addr(true);
  this->server_.init_asio();

  this->server_.set_open_handler([&](websocketpp::connection_hdl hdl) { this->onOpen(hdl); });
  this->server_.set_message_handler([&](websocketpp::connection_hdl hdl, message_t msg) { this->onMessage(hdl, msg); });

  this->drive_pub_ =
      this->create_publisher<geometry_msgs::msg::Vector3>("mc/drive_request", rclcpp::QoS(rclcpp::KeepAll()));

  this->operationMode_pub_ =
    this->create_publisher<std_msgs::msg::String>("mc/operation_mode", rclcpp::QoS(rclcpp::KeepAll()));

  this->elbow_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/elbow_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->shoulder_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/shoulder_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->hand_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/hand_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->forearm_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/forearm_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->armBase_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/armBase_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->wristPitch_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/wristPitch_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->wristRoll_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/wristRoll_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->handActuator_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/handActuator_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->laser_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/laser_power", rclcpp::QoS(rclcpp::KeepAll()));
  this->lights_pub_ =
      this->create_publisher<std_msgs::msg::Float64>("mc/lights_power", rclcpp::QoS(rclcpp::KeepAll()));
}

MissionControlBridge::~MissionControlBridge() {
  RCLCPP_INFO(this->get_logger(), "shutting down...");
}

void MissionControlBridge::handleEmergencyStop(bool stop) const {
  RCLCPP_DEBUG(this->get_logger(), "emergency stop request: stop=%s", stop ? "true" : "false");

  if (stop) {
    RCLCPP_WARN(this->get_logger(), "e_stop action server is not set up");
  }

  // TODO: invoke the "e_stop" action
}

void MissionControlBridge::handleEnableMotors(bool enable) const {
  RCLCPP_DEBUG(this->get_logger(), "enable motors request: %s", enable ? "enable" : "disable");
  RCLCPP_WARN(this->get_logger(), "the motor action server is not set up");

  // TODO: send the enable-motors action
}

void MissionControlBridge::handleOperationMode(const std::string msg) const {
  std_msgs::msg::String mode;
  mode.data = msg;

  RCLCPP_INFO(this->get_logger(), "operation mode: %s", mode.data.c_str());

  this->operationMode_pub_->publish(mode);
}

void MissionControlBridge::handleDriveRequest(const mc::msg::DriveRequest::SharedPtr msg) const {
  geometry_msgs::msg::Vector3 dir = msg->dir;

  RCLCPP_INFO(this->get_logger(), "drive: forward=%f rotate=%f", dir.x, dir.y);

  this->drive_pub_->publish(dir);
}

void MissionControlBridge::handleJointPowerRequest(const mc::msg::JointPowerRequest::SharedPtr msg) const {
  std::string joint = msg->joint;
  float power = msg->power;

  RCLCPP_INFO(this->get_logger(), "%s at %f", joint.c_str(), power);

  can::msg::CANDevice device;
  auto motor = mc::jointMotorMap.find(frozen::string(joint));
  if (motor == mc::jointMotorMap.end()) {
    // go to other part
    RCLCPP_ERROR(this->get_logger(), "no defined control for joint %s!", joint.c_str());
    return;
  } else if (motor->second == "elbow") {
    this->elbow_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));

    // device = mc::motorDeviceMap.find(motor->second)->second;
    // float vel = power * 10.0f;

    // can::msg::CANPacket packet = can::createMotorVelocityPacket(device, vel);
    // this->can_pub_->publish(packet);
  } else if (motor->second == "shoulder") {
    this->shoulder_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  }  else if (motor->second == "hand") {
    this->hand_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "forearm") {
    this->forearm_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "armBase") {
    this->armBase_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "wristPitch") {
    this->wristPitch_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "wristRoll") {
    this->wristRoll_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "handActuator") {
    this->handActuator_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "laser") {
    this->laser_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  } else if (motor->second == "lights") {
    this->lights_pub_->publish(std_msgs::build<std_msgs::msg::Float64>().data(power));
  }
}

void MissionControlBridge::tryConnect() {
  try {
    this->server_.listen(this->port_);
    this->server_.start_accept();
    this->server_.run();
  } catch (const websocketpp::exception& e) {
    RCLCPP_ERROR(this->get_logger(), "An error occurred while starting: %s", e.what());
  }
}

void MissionControlBridge::onOpen(websocketpp::connection_hdl hdl) {
  auto conn = this->server_.get_con_from_hdl(hdl);
  std::string client = conn->get_remote_endpoint();
  std::string path = conn->get_resource();

  RCLCPP_INFO(this->get_logger(), "Endpoint=%s : Connection opened from %s", path.c_str(), client.c_str());
}

void MissionControlBridge::onMessage(websocketpp::connection_hdl hdl,
                                     std::shared_ptr<websocketpp::config::core::message_type> message) {
  auto conn = this->server_.get_con_from_hdl(hdl);
  std::string path = conn->get_resource();

  std::string str = message->get_payload();

  RCLCPP_INFO(this->get_logger(), "Message on %s: %s", path.c_str(), str.c_str());

  nlohmann::json j = nlohmann::json::parse(str, nullptr, false);

  if (j["type"]=="jointPowerRequest") {
    auto req = std::make_shared<mc::msg::JointPowerRequest>();
    req->joint = j.value("joint", std::string());
    req->power = j.value("power", 0.0f);
    handleJointPowerRequest(req);
  } else if (j["type"]=="driveRequest") {
    auto req = std::make_shared<mc::msg::DriveRequest>();
    req->dir.x = j.value("straight", 0.0);
    req->dir.y = 0.0 - j.value("steer", 0.0);
    handleDriveRequest(req);
  } else if (j["type"]=="emergencyStopRequest") {
    bool stop = j.value("stop", false);
    handleEmergencyStop(stop);
  } else if (j["type"] == "operationModeRequest") {
    handleOperationMode(j.value("mode", std::string()));
  } else if (j["type"] == "enableMotorsRequest") {
    handleEnableMotors(j.value("enabled", true));
  }
}

}  // namespace mc

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);

  rclcpp::executors::SingleThreadedExecutor executor;
  auto node = std::make_shared<mc::MissionControlBridge>();
  executor.add_node(node);

  std::thread thread = std::thread([node]() {
    while (rclcpp::ok()) {
      node->tryConnect();
    }
  });

  while (rclcpp::ok()) {
    executor.spin();
  }

  rclcpp::shutdown();
  // thread.join();

  return 0;
}
