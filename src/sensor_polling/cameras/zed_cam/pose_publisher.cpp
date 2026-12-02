#include "publisher.hpp"

void ZedCamNode::odom_publisher_callback() {
    sl::Pose zed_pose;
    sl::POSITIONAL_TRACKING_STATE err = zed_cam_.getPosition(zed_pose, sl::REFERENCE_FRAME::WORLD);
    if (err != sl::POSITIONAL_TRACKING_STATE::OK) {
        RCLCPP_ERROR(get_logger(), "Error: Could not retrieve pose from ZED camera. Received error code: %s", interpret_positional_tracking_state(err).c_str());
        return;
    }
    nav_msgs::msg::Odometry odom_msg;
    odom_msg.header.stamp = rclcpp::Time(zed_pose.timestamp.getNanoseconds());
    odom_msg.header.frame_id = "zed_odom";
    odom_msg.child_frame_id = "camera_link";
    odom_msg.pose.pose.position.x = zed_pose.pose_data.getTranslation()[0];
    odom_msg.pose.pose.position.y = zed_pose.pose_data.getTranslation()[1];
    odom_msg.pose.pose.position.z = zed_pose.pose_data.getTranslation()[2];
    odom_msg.pose.pose.orientation.x = zed_pose.pose_data.getOrientation()[0];
    odom_msg.pose.pose.orientation.y = zed_pose.pose_data.getOrientation()[1];
    odom_msg.pose.pose.orientation.z = zed_pose.pose_data.getOrientation()[2];
    odom_msg.pose.pose.orientation.w = zed_pose.pose_data.getOrientation()[3];
    for (int i = 0; i < 36; ++i) {
        odom_msg.pose.covariance[i] = static_cast<double>(zed_pose.pose_covariance[i]);
    }
    odom_msg.twist.twist.linear.x = static_cast<double>(zed_pose.twist[0]);
    odom_msg.twist.twist.linear.y = static_cast<double>(zed_pose.twist[1]);
    odom_msg.twist.twist.linear.z = static_cast<double>(zed_pose.twist[2]);
    odom_msg.twist.twist.angular.x = static_cast<double>(zed_pose.twist[3]);
    odom_msg.twist.twist.angular.y = static_cast<double>(zed_pose.twist[4]);
    odom_msg.twist.twist.angular.z = static_cast<double>(zed_pose.twist[5]);
    for (int i = 0; i < 36; ++i) {
        odom_msg.twist.covariance[i] = static_cast<double>(zed_pose.twist_covariance[i]);
    }
    publisher_odom_->publish(odom_msg);
}