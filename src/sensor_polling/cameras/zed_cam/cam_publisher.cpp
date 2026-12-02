#include "publisher.hpp"

void ZedCamNode::image_publisher_callback()
{
    sl::ERROR_CODE err = zed_cam_.grab(runtime_params_);
    if (err != sl::ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not grab image from ZED camera. Received error code: %s", interpret_error_code(err).c_str());
        if (err == sl::ERROR_CODE::CORRUPTED_FRAME) {
            std::string msg = "Health Status From ZED Camera: " + interpret_health_status(zed_cam_.getHealthStatus());
            RCLCPP_ERROR(get_logger(), msg.c_str());
        }
        return;
    }
    sl::Mat left_image, right_image;
    zed_cam_.retrieveImage(left_image, sl::VIEW::LEFT, sl::MEM::CPU);
    zed_cam_.retrieveImage(right_image, sl::VIEW::RIGHT, sl::MEM::CPU);
    cv::Mat cv_left_image = cv::Mat((int)left_image.getHeight(), (int)left_image.getWidth(), CV_8UC4, left_image.getPtr<sl::uchar1>(sl::MEM::CPU));
    cv::Mat cv_right_image = cv::Mat((int)right_image.getHeight(), (int)right_image.getWidth(), CV_8UC4, right_image.getPtr<sl::uchar1>(sl::MEM::CPU));
    std_msgs::msg::Header header_left;
    header_left.stamp = rclcpp::Time(left_image.timestamp.getNanoseconds()); 
    header_left.frame_id = "zed_left_camera";
    std_msgs::msg::Header header_right;
    header_right.stamp = rclcpp::Time(right_image.timestamp.getNanoseconds()); 
    header_right.frame_id = "zed_right_camera";
    sensor_msgs::msg::Image::SharedPtr message_left = cv_bridge::CvImage(header_left, sensor_msgs::image_encodings::BGR8, cv_left_image).toImageMsg();
    sensor_msgs::msg::Image::SharedPtr message_right = cv_bridge::CvImage(header_right, sensor_msgs::image_encodings::BGR8, cv_right_image).toImageMsg();
    left_image_publisher_->publish(*message_left);
    right_image_publisher_->publish(*message_right);
}
