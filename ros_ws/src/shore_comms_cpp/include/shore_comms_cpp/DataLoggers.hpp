#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/data_receivers/ROSDataReceiver.hpp"
#include <memory>
#include <vector>
#include <rclcpp/rclcpp.hpp>

#include "data_transmitter/WebsocketDataTransmitter.hpp"

class DataLoggers {
public:
    // Subscribes to topic_name and forwards its messages to a new logger of type L.
    // Any extra arguments are passed to L's constructor after the standard ones.
    template<typename T, typename L, typename... Args>
    void addDataLogger(const std::string &topic_name, rclcpp::Node::SharedPtr node, const rclcpp::QoS& qos = 10, Args &&... logger_args) {
        RCLCPP_INFO(node->get_logger(), "Logging <%s> with custom msg of <%s>",
                    topic_name.c_str(), rosidl_generator_traits::name<T>());
        auto data_receiver = std::make_shared<ROSDataReceiver<T> >(topic_name, node, qos);
        auto data_logger = std::make_shared<L>(data_receiver, this->data_transmitter, replay_mode,
                                               std::forward<Args>(logger_args)...);

        data_loggers_.push_back(data_logger);
    }

    void use_websockets(const rclcpp::Node::SharedPtr &node, const WebsocketConfig &config) {
        this->websocket_transmitter = std::make_shared<WebsocketDataTransmitter>(node, config);
        this->data_transmitter = this->websocket_transmitter;
    }

    void set_data_send_rate(const int data_send_rate_ms) const {
        if (this->websocket_transmitter) {
            this->websocket_transmitter->set_data_send_rate(data_send_rate_ms);
        }
    }

    // Sends a log entry straight to the transmitter, without a ROS topic
    void send_log(const LogData &log) const {
        this->data_transmitter->send_log(log);
    }

    void set_replay_mode(bool replay_mode) {
        this->replay_mode = replay_mode;
    }

private:
    std::vector<std::shared_ptr<IDataLoggerBase> > data_loggers_;
    std::shared_ptr<IDataTransmitter> data_transmitter;
    std::shared_ptr<WebsocketDataTransmitter> websocket_transmitter;
    bool replay_mode = false;
};
