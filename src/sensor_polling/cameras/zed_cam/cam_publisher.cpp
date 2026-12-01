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
    
    

}
