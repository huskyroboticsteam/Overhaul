#include "publisher.hpp"

void ZedCamNode::depth_publisher_callback() {
    std::shared_ptr<sensor_msgs::msg::Image> depth_image_left = get_depth_map(sl::MEASURE::DEPTH, "zed_left_camera");    
    if (depth_image_left != nullptr) {
        publisher_depth_map_left_->publish(*depth_image_left);
    }
    std::shared_ptr<sensor_msgs::msg::Image> depth_image_right = get_depth_map(sl::MEASURE::DEPTH_RIGHT, "zed_right_camera");
    if (depth_image_right != nullptr) {
        publisher_depth_map_right_->publish(*depth_image_right);
    }
    std::shared_ptr<sensor_msgs::msg::PointCloud2> point_cloud = get_point_cloud(sl::MEASURE::XYZBGRA, "zed_left_camera");
    if (point_cloud != nullptr) {
        publisher_point_cloud_left_->publish(*point_cloud);
    }
    std::shared_ptr<sensor_msgs::msg::PointCloud2> point_cloud_right = get_point_cloud(sl::MEASURE::XYZBGRA_RIGHT, "zed_right_camera");
    if (point_cloud_right != nullptr) {
        publisher_point_cloud_right_->publish(*point_cloud_right);
    }
}

std::shared_ptr<sensor_msgs::msg::Image> ZedCamNode::get_depth_map(sl::MEASURE measure, std::string frame_id) {
    sl::Mat depth_map;
    sl::ERROR_CODE err = zed_cam_.retrieveMeasure(depth_map, measure, sl::MEM::CPU);
    if (err != sl::ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not retrieve depth map from ZED camera. Received error code: %s", interpret_error_code(err).c_str());
        return nullptr;
    }
    cv::Mat depth_map_img = cv::Mat((int)depth_map.getHeight(), (int)depth_map.getWidth(), CV_32FC1, depth_map.getPtr<sl::float1>(sl::MEM::CPU));
    std_msgs::msg::Header header;
    header.stamp = rclcpp::Time(depth_map.timestamp.getNanoseconds()); 
    header.frame_id = frame_id;
    sensor_msgs::msg::Image::SharedPtr message = cv_bridge::CvImage(header, sensor_msgs::image_encodings::TYPE_32FC1, depth_map_img).toImageMsg();
    return message;
}

std::shared_ptr<sensor_msgs::msg::PointCloud2> ZedCamNode::get_point_cloud(sl::MEASURE measure, std::string frame_id) {
    sl::Mat point_cloud;
    sl::ERROR_CODE err = zed_cam_.retrieveVoxelMeasure(point_cloud, measure, sl::MEM::CPU, get_voxel_measure_params());
    if (err != sl::ERROR_CODE::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "Error: Could not retrieve point cloud from ZED camera. Received error code: %s", interpret_error_code(err).c_str());
        return nullptr;
    }
    int width = point_cloud.getWidth();
    int height = point_cloud.getHeight();
    int pts_count = width * height;
    sensor_msgs::msg::PointCloud2 message;
    message.header.frame_id = frame_id;
    message.header.stamp = rclcpp::Time(point_cloud.timestamp.getNanoseconds());
    int val = 1;
    message.is_bigendian = !(*reinterpret_cast<char *>(&val) == 1);  // should be false but just in case jetson/zed is weird
    message.is_dense = false;
    message.width = width;
    message.height = height;
    sensor_msgs::PointCloud2Modifier modifier(message);
    modifier.setPointCloud2Fields(
        4, "x", 1, sensor_msgs::msg::PointField::FLOAT32, 
        "y", 1, sensor_msgs::msg::PointField::FLOAT32, 
        "z", 1, sensor_msgs::msg::PointField::FLOAT32, 
        "rgb", 1, sensor_msgs::msg::PointField::FLOAT32);   // should work for bgr as well
    
    // quick thing about why this works: in ros2 the data for color for PointCloud2 is actually stored backward, so when we memcpy bgra data into rbg it should work
    // bc in our mat the data is stored as B, G, R, A, and in PC2 its B, G, R, and a empty byte. this is stated in the sensor_msgs/point_cloud2_iterator.hpp file
    memcpy(
        message.data.data(), point_cloud.getPtr<sl::float4>(sl::MEM::CPU),
        static_cast<size_t>(pts_count) * 4 * sizeof(float)
    );   // im sure this wont cause us any problems 
    return std::make_shared<sensor_msgs::msg::PointCloud2>(message);
}