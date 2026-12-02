#pragma once

// Only include this from the explicit instantiation files in
// src/data_receivers/instantiations/. Including it anywhere else brings back the slow
// create_subscription<T> instantiation in that file.

#include <rclcpp/rclcpp.hpp>
#include "shore_comms_cpp/data_receivers/ROSDataReceiver.hpp"

template<typename T>
ROSDataReceiver<T>::ROSDataReceiver(const std::string &topic_name,
                                    rclcpp::Node::SharedPtr &node)
    : IDataReceiver<T>(topic_name),
      node_(node) {
    // Create ROS subscription
    RCLCPP_INFO(node->get_logger(), "Logging topic '%s'", topic_name.c_str());
    sub_ = node_->create_subscription<T>(
        topic_name, 10,
        [this](T data_msg) {
            this->on_data(data_msg);
        });
}
