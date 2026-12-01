#include "publisher.hpp"

void ZedCamPublisher::image_and_imu_publisher_callback()
{
    ERROR_CODE err = zed_cam_.grab(runtime_params_);
    if (err != ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not grab image from ZED camera. Received error code: %s", interpret_error_code(err).c_str());
        if (err == ERROR_CODE::CORRUPTED_FRAME) {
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
    header_left.stamp = this->now();
    header_left.frame_id = "zed_left_camera";
    std_msgs::msg::Header header_right;
    header_right.stamp = this->now();
    header_right.frame_id = "zed_right_camera";
    sensor_msgs::msg::Image::SharedPtr message_left = cv_bridge::CvImage(header_left, sensor_msgs::image_encodings::BGR8, cv_left_image).toImageMsg();
    sensor_msgs::msg::Image::SharedPtr message_right = cv_bridge::CvImage(header_right, sensor_msgs::image_encodings::BGR8, cv_right_image).toImageMsg();
    sl::SensorsData sensors_data_;
    ERROR_CODE err_sens = zed_cam_.getSensorsData(sensors_data_, sl::TIME_REFERENCE::IMAGE);
    if (err_sens != ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not retrieve sensor data from ZED camera. Received error code: %s", interpret_error_code(err_sens).c_str());
    } else {
        sl::SensorsData::IMUData imu_data = sensors_data_.imu;
        sensor_msgs::msg::Imu imu_msg;
        imu_msg.header.stamp = this->now();
        imu_msg.header.frame_id = "zed_imu";
        sl::Orientation orientation = imu_data.pose.getOrientation();
        imu_msg.orientation.x = orientation(0);
        imu_msg.orientation.y = orientation(1);
        imu_msg.orientation.z = orientation(2);
        imu_msg.orientation.w = orientation(3);
        imu_msg.orientation_covariance = {imu_data.pose_covariance(0, 0), imu_data.pose_covariance(0, 1), imu_data.pose_covariance(0, 2),
                                          imu_data.pose_covariance(1, 0), imu_data.pose_covariance(1, 1), imu_data.pose_covariance(1, 2),
                                          imu_data.pose_covariance(2, 0), imu_data.pose_covariance(2, 1), imu_data.pose_covariance(2, 2)};
        constexpr double DEG2RAD = 3.14159265358979323846 / 180.0;
        constexpr double DEG2RAD_SQ = DEG2RAD * DEG2RAD;
        imu_msg.angular_velocity.x = imu_data.angular_velocity[0] * DEG2RAD;
        imu_msg.angular_velocity.y = imu_data.angular_velocity[1] * DEG2RAD;
        imu_msg.angular_velocity.z = imu_data.angular_velocity[2] * DEG2RAD;
        imu_msg.angular_velocity_covariance = {imu_data.angular_velocity_covariance(0, 0) * DEG2RAD_SQ, imu_data.angular_velocity_covariance(0, 1) * DEG2RAD_SQ, imu_data.angular_velocity_covariance(0, 2) * DEG2RAD_SQ,
                                               imu_data.angular_velocity_covariance(1, 0) * DEG2RAD_SQ, imu_data.angular_velocity_covariance(1, 1) * DEG2RAD_SQ, imu_data.angular_velocity_covariance(1, 2) * DEG2RAD_SQ,
                                               imu_data.angular_velocity_covariance(2, 0) * DEG2RAD_SQ, imu_data.angular_velocity_covariance(2, 1) * DEG2RAD_SQ, imu_data.angular_velocity_covariance(2, 2) * DEG2RAD_SQ};
        imu_msg.linear_acceleration.x = imu_data.linear_acceleration[0];
        imu_msg.linear_acceleration.y = imu_data.linear_acceleration[1];
        imu_msg.linear_acceleration.z = imu_data.linear_acceleration[2];
        imu_msg.linear_acceleration_covariance = {imu_data.linear_acceleration_covariance(0, 0), imu_data.linear_acceleration_covariance(0, 1), imu_data.linear_acceleration_covariance(0, 2),
                                                  imu_data.linear_acceleration_covariance(1, 0), imu_data.linear_acceleration_covariance(1, 1), imu_data.linear_acceleration_covariance(1, 2),
                                                  imu_data.linear_acceleration_covariance(2, 0), imu_data.linear_acceleration_covariance(2, 1), imu_data.linear_acceleration_covariance(2, 2)};
        imu_publisher_->publish(imu_msg);
    }
    left_image_publisher_->publish(*message_left);
    right_image_publisher_->publish(*message_right);
}
