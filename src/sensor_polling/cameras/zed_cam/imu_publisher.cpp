#include "publisher.hpp"

void ZedCamNode::imu_publisher_callback() {
    std::vector<sl::SensorsData> sensors_data_vec;
    sl::ERROR_CODE err_sens = zed_cam_.getSensorsDataBatch(sensors_data_vec);
    if (err_sens != sl::ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not retrieve sensor data from ZED camera. Received error code: %s", interpret_error_code(err_sens).c_str());
    } else {
        for (const auto& sensors_data_ : sensors_data_vec) {
            sl::SensorsData::IMUData imu_data = sensors_data_.imu;
            sensor_msgs::msg::Imu imu_msg;
            imu_msg.header.stamp = rclcpp::Time(imu_data.timestamp.getNanoseconds()); 
            imu_msg.header.frame_id = "zed_imu";
            sl::Orientation orientation = imu_data.pose.getOrientation();
            imu_msg.orientation.x = orientation[0];
            imu_msg.orientation.y = orientation[1];
            imu_msg.orientation.z = orientation[2];
            imu_msg.orientation.w = orientation[3];
            constexpr double DEG2RAD = 3.14159265358979323846 / 180.0;
            constexpr double DEG2RAD_SQ = DEG2RAD * DEG2RAD;
            imu_msg.orientation_covariance = {imu_data.pose_covariance.r00 * DEG2RAD_SQ, imu_data.pose_covariance.r01 * DEG2RAD_SQ, imu_data.pose_covariance.r02 * DEG2RAD_SQ,
                                            imu_data.pose_covariance.r10 * DEG2RAD_SQ, imu_data.pose_covariance.r11 * DEG2RAD_SQ, imu_data.pose_covariance.r12 * DEG2RAD_SQ,
                                            imu_data.pose_covariance.r20 * DEG2RAD_SQ, imu_data.pose_covariance.r21 * DEG2RAD_SQ, imu_data.pose_covariance.r22 * DEG2RAD_SQ};
            imu_msg.angular_velocity.x = imu_data.angular_velocity[0] * DEG2RAD;
            imu_msg.angular_velocity.y = imu_data.angular_velocity[1] * DEG2RAD;
            imu_msg.angular_velocity.z = imu_data.angular_velocity[2] * DEG2RAD;
            imu_msg.angular_velocity_covariance = {imu_data.angular_velocity_covariance.r00 * DEG2RAD_SQ, imu_data.angular_velocity_covariance.r01 * DEG2RAD_SQ, imu_data.angular_velocity_covariance.r02 * DEG2RAD_SQ,
                                                imu_data.angular_velocity_covariance.r10 * DEG2RAD_SQ, imu_data.angular_velocity_covariance.r11 * DEG2RAD_SQ, imu_data.angular_velocity_covariance.r12 * DEG2RAD_SQ,
                                                imu_data.angular_velocity_covariance.r20 * DEG2RAD_SQ, imu_data.angular_velocity_covariance.r21 * DEG2RAD_SQ, imu_data.angular_velocity_covariance.r22 * DEG2RAD_SQ};
            imu_msg.linear_acceleration.x = imu_data.linear_acceleration[0];
            imu_msg.linear_acceleration.y = imu_data.linear_acceleration[1];
            imu_msg.linear_acceleration.z = imu_data.linear_acceleration[2];
            imu_msg.linear_acceleration_covariance = {imu_data.linear_acceleration_covariance.r00, imu_data.linear_acceleration_covariance.r01, imu_data.linear_acceleration_covariance.r02,
                                                    imu_data.linear_acceleration_covariance.r10, imu_data.linear_acceleration_covariance.r11, imu_data.linear_acceleration_covariance.r12,
                                                    imu_data.linear_acceleration_covariance.r20, imu_data.linear_acceleration_covariance.r21, imu_data.linear_acceleration_covariance.r22};
            imu_publisher_->publish(imu_msg);
        } 
    }
}