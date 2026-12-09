#pragma once

// Only include this from the explicit instantiation files in
// src/data_receivers/instantiations/. Including it anywhere else brings back the slow
// create_subscription<T> instantiation in that file.

#include <rclcpp/rclcpp.hpp>
#include "shore_comms_cpp/data_receivers/ROSDataReceiver.hpp"

template<typename T>
ROSDataReceiver<T>::ROSDataReceiver(const std::string &topic_name,
                                    rclcpp::Node::SharedPtr &node, const rclcpp::QoS& qos)
    : IDataReceiver<T>(topic_name),
      node_(node) {
    // Create ROS subscription
    sub_ = node_->create_subscription<T>(
        topic_name, qos,
        [this](T data_msg) {
            this->on_data(data_msg);
        });
}
