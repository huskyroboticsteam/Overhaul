#include "publisher.hpp"

ZedCamPublisher::startObjectDetection() {
    zed_cam_.enableObjectDetection(get_object_detection_params());
    zed_cam_.setCustomObjectDetectionRuntimeParameters(get_custom_object_detection_runtime_params());
    object_detection_enabled_ = true;
}

ZedCamPublisher::startBodyTracking() {
    zed_cam_.enableBodyTracking(get_body_tracking_params());
    zed_cam_.setBodyTrackingRuntimeParameters(get_body_tracking_runtime_params());
    body_tracking_enabled_ = true;
}

ZedCamPublisher::stopObjectDetection() {
    zed_cam_.disableObjectDetection(0);
    object_detection_enabled_ = false;
}

ZedCamPublisher::stopBodyTracking() {
    zed_cam_.disableBodyTracking(1);
    body_tracking_enabled_ = false;
}