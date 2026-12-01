#pragma once

#include <sl/Camera.hpp>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include <opencv2/opencv.hpp>
#include "cv_bridge/cv_bridge.hpp"

class ZedCamPublisher : public rclcpp::Node
{
public:
    ZedCamPublisher();

private:
    void image_and_imu_publisher_callback();
    void start_object_detection();
    void start_body_tracking();
    void stop_object_detection();
    void stop_body_tracking();

    sl::Camera zed_cam_;
    sl::InitParameters init_params_;
    sl::RuntimeParameters runtime_params_;
    rclcpp::TimerBase::SharedPtr timer_cam_image_publisher_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_right_cam_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_left_cam_;
    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr publisher_imu_;
    bool object_detection_enabled_ = false;
    bool body_tracking_enabled_ = false;
};

std::map<sl::VIDEO_SETTINGS, int> get_video_settings();
sl::RuntimeParameters get_runtime_params();
sl::ObjectDetectionParameters get_object_detection_params();
sl::CustomObjectDetectionRuntimeParameters get_custom_object_detection_runtime_params();
sl::PositionalTrackingParameters get_positional_tracking_params();
sl::InitParameters get_camera_init_params();
sl::BodyTrackingParameters get_body_tracking_params();
sl::BodyTrackingRuntimeParameters get_body_tracking_runtime_params();
std::string interpret_error_code(sl::ERROR_CODE err);
std::string interpret_health_status(sl::HealthStatus health_status);
