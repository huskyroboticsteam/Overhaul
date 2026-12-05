#pragma once

#include <sl/Camera.hpp>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/point_cloud2.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include <opencv2/opencv.hpp>
#include "cv_bridge/cv_bridge.h"
#include "std_srvs/srv/trigger.hpp"
#include "std_srvs/srv/empty.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "sensor_msgs/image_encodings.hpp"
#include "sensor_msgs/point_cloud2_iterator.hpp"
#include "vision_msgs/msg/detection2_d.hpp"

class ZedCamNode : public rclcpp::Node
{
public:
    ZedCamNode();

private:

    // publisher callbacks
    void image_publisher_callback();
    void imu_publisher_callback();
    void odom_publisher_callback();
    void depth_publisher_callback();
    void object_publisher_callback();
    // body tracking

    // service callbacks
    void start_object_detection(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response);
    void start_body_tracking(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response);
    void stop_object_detection(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response);
    void stop_body_tracking(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response);
    void get_object_detection_enabled(std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    void get_body_tracking_enabled(std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    // helper methods
    std::shared_ptr<sensor_msgs::msg::Image> get_depth_map(sl::MEASURE measure, std::string frame_id);
    std::shared_ptr<sensor_msgs::msg::PointCloud2> get_point_cloud(sl::MEASURE measure, std::string frame_id);

    // ZED camera objects
    sl::Camera zed_cam_;
    sl::InitParameters init_params_;
    sl::RuntimeParameters runtime_params_;
    sl::Objects objects_;

    // ROS2 objects
    rclcpp::TimerBase::SharedPtr timer_cam_image_publisher_;
    rclcpp::TimerBase::SharedPtr timer_imu_publisher_;
    rclcpp::TimerBase::SharedPtr timer_depth_publisher_;
    rclcpp::TimerBase::SharedPtr timer_odom_publisher_;
    rclcpp::TimerBase::SharedPtr timer_detection_publisher_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_right_cam_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_left_cam_;
    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr publisher_imu_;
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr publisher_odom_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_depth_map_left_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_depth_map_right_;
    rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr publisher_point_cloud_left_;
    rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr publisher_point_cloud_right_;
    rclcpp::Publisher<vision_msgs::msg::Detection2D>::SharedPtr publisher_object_detection_;
    rclcpp::Service<std_srvs::srv::Empty>::SharedPtr service_start_object_detection_;
    rclcpp::Service<std_srvs::srv::Empty>::SharedPtr service_stop_object_detection_;
    rclcpp::Service<std_srvs::srv::Empty>::SharedPtr service_start_body_tracking_;
    rclcpp::Service<std_srvs::srv::Empty>::SharedPtr service_stop_body_tracking_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr service_get_object_detection_enabled_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr service_get_body_tracking_enabled_;

    bool zed_cam_opened_ = false;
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
sl::VoxelMeasureParameters get_voxel_measure_params();

std::string interpret_error_code(sl::ERROR_CODE err);
std::string interpret_health_status(sl::HealthStatus health_status);
std::string interpret_positional_tracking_state(sl::POSITIONAL_TRACKING_STATE state);
