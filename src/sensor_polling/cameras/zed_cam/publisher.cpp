#include <chrono>
#include <functional>
#include <memory>

#include "publisher.hpp"

using namespace std::chrono_literals;

ZedCamNode::ZedCamNode() : Node("zed_cam_node")
{
    init_params_ = get_camera_init_params();
    sl::ERROR_CODE err = zed_cam_.open(init_params_);
    if (err != sl::ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not open the ZED camera. Received error code: %s", interpret_error_code(err).c_str());
        rclcpp::shutdown();
    }
    std::map<sl::VIDEO_SETTINGS, int> video_settings = get_video_settings();
    for (const std::pair<sl::VIDEO_SETTINGS, int>& pair : video_settings) {
        zed_cam_.setCameraSettings(pair.first, pair.second);
    }
    runtime_params_ = get_runtime_params();
    zed_cam_.enablePositionalTracking(get_positional_tracking_params());

    publisher_right_cam_ = create_publisher<sensor_msgs::msg::Image>("/video/zed/right", 10);
    publisher_left_cam_ = create_publisher<sensor_msgs::msg::Image>("/video/zed/left", 10);
    publisher_imu_ = create_publisher<sensor_msgs::msg::Imu>("/imu/zed", 10);
    publisher_odom_ = create_publisher<nav_msgs::msg::Odometry>("/odom/zed", 10);
    publisher_depth_map_left_ = create_publisher<sensor_msgs::msg::Image>("/depth/zed/left", 10);
    publisher_depth_map_right_ = create_publisher<sensor_msgs::msg::Image>("/depth/zed/right", 10);
    publisher_point_cloud_left_ = create_publisher<sensor_msgs::msg::PointCloud2>("/point_cloud/zed/left", 10);
    publisher_point_cloud_right_ = create_publisher<sensor_msgs::msg::PointCloud2>("/point_cloud/zed/right", 10);
    publisher_object_detection_ = create_publisher<vision_msgs::msg::Detection2d>("/object_detection/zed", 10);
    timer_depth_publisher_ = create_wall_timer(
        1000ms / init_params_.camera_fps,
        std::bind(&ZedCamNode::depth_publisher_callback, this));
    timer_cam_image_publisher_ = create_wall_timer(
        1000ms / init_params_.camera_fps,
        std::bind(&ZedCamNode::image_publisher_callback, this));
    timer_imu_publisher_ = create_wall_timer(
        1000ms / init_params_.camera_fps,
        std::bind(&ZedCamNode::imu_publisher_callback, this));
    timer_odom_publisher_ = create_wall_timer(
        1000ms / init_params_.camera_fps,      // can also be 1000ms / 80
        std::bind(&ZedCamNode::odom_publisher_callback, this));
    timer_detection_publisher_ = create_wall_timer(
        1000ms / init_params_.camera_fps,
        std::bind(&ZedCamNode::object_publisher_callback, this));
    service_start_object_detection_ = create_service<std_srvs::srv::Empty>(
        "/zed_cam/start_object_detection",
        std::bind(&ZedCamNode::start_object_detection, this, std::placeholders::_1, std::placeholders::_2));
    service_stop_object_detection_ = create_service<std_srvs::srv::Empty>(
        "/zed_cam/stop_object_detection",
        std::bind(&ZedCamNode::stop_object_detection, this, std::placeholders::_1, std::placeholders::_2));
    service_start_body_tracking_ = create_service<std_srvs::srv::Empty>(
        "/zed_cam/start_body_tracking",
        std::bind(&ZedCamNode::start_body_tracking, this, std::placeholders::_1, std::placeholders::_2));
    service_stop_body_tracking_ = create_service<std_srvs::srv::Empty>(
        "/zed_cam/stop_body_tracking",
        std::bind(&ZedCamNode::stop_body_tracking, this, std::placeholders::_1, std::placeholders::_2));
    service_get_object_detection_enabled_ = create_service<std_srvs::srv::Trigger>(
        "/zed_cam/get_object_detection_status",
        std::bind(&ZedCamNode::get_object_detection_enabled, this, std::placeholders::_1, std::placeholders::_2));
    service_get_body_tracking_enabled_ = create_service<std_srvs::srv::Trigger>(
        "/zed_cam/get_body_tracking_status",
        std::bind(&ZedCamNode::get_body_tracking_enabled, this, std::placeholders::_1, std::placeholders::_2));
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ZedCamNode>());
    rclcpp::shutdown();
    return 0;
}
