#include "publisher.hpp"

void ZedCamNode::start_object_detection(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response) {
    zed_cam_.enableObjectDetection(get_object_detection_params());
    zed_cam_.setCustomObjectDetectionRuntimeParameters(get_custom_object_detection_runtime_params());
    objects_ = sl::Objects();
    object_detection_enabled_ = true;
}

void ZedCamNode::start_body_tracking(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response) {
    zed_cam_.enableBodyTracking(get_body_tracking_params());
    zed_cam_.setBodyTrackingRuntimeParameters(get_body_tracking_runtime_params());
    body_tracking_enabled_ = true;
}

void ZedCamNode::stop_object_detection(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response) {
    zed_cam_.disableObjectDetection(0);
    object_detection_enabled_ = false;
}

void ZedCamNode::stop_body_tracking(std::shared_ptr<std_srvs::srv::Empty::Request> request, std::shared_ptr<std_srvs::srv::Empty::Response> response) {
    zed_cam_.disableBodyTracking(1);
    body_tracking_enabled_ = false;
}

void ZedCamNode::get_object_detection_enabled(std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
    response->success = object_detection_enabled_;
    response->message = object_detection_enabled_ ? "true" : "false";
}

void ZedCamNode::get_body_tracking_enabled(std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
    response->success = body_tracking_enabled_;
    response->message = body_tracking_enabled_ ? "true" : "false";
}