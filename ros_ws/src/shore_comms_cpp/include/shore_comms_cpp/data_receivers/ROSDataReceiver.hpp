#pragma once

#include <rclcpp/node.hpp>
#include <rclcpp/subscription_base.hpp>
#include <memory>
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <string>

// The constructor (which calls create_subscription<T>) is intentionally NOT defined here.
// Instantiating rclcpp's subscription templates is very expensive to compile, so each
// message type is explicitly instantiated once in its own file under
// src/data_receivers/instantiations/. Those files compile in parallel and are only rebuilt
// when they change.
//
// Adding a new message type: create a new file in that folder (copy an existing one) and
// add it to CMakeLists.txt. Forgetting this gives an "undefined reference to
// ROSDataReceiver<...>::ROSDataReceiver" link error.
template<typename T>
class ROSDataReceiver : public IDataReceiver<T> {
public:
    explicit ROSDataReceiver(const std::string &topic_name,
                             rclcpp::Node::SharedPtr &node, const rclcpp::QoS& qos = 10);

    void on_data(T data_msg) override {
        if (this->callback) {
            this->callback(data_msg);
        }
    }

private:
    rclcpp::Node::SharedPtr node_;
    // Held through the non-template base so that this header doesn't instantiate
    // rclcpp::Subscription<T>.
    rclcpp::SubscriptionBase::SharedPtr sub_;
};
