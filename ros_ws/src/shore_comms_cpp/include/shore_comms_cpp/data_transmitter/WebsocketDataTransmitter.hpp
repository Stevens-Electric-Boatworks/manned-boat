//
// Created by ishaan on 11/12/25.
//

#pragma once
#include "boat_data_interfaces/msg/can_bus_status.hpp"
#include "shore_comms_cpp/IDataTransmitter.h"
#include "ixwebsocket/IXWebSocket.h"
#include <boat_common_libs_cpp/AlarmPublisher.hpp>
#include <atomic>
#include <cstdint>

struct WebsocketConfig {
    std::string shore_uri;
    std::string boat_type;
    // How often data is sent to the shore server, in milliseconds
    int data_send_rate_ms;
    bool replay_mode;
};

class WebsocketDataTransmitter : public IDataTransmitter {
public:
    explicit WebsocketDataTransmitter(const rclcpp::Node::SharedPtr &node, const WebsocketConfig &config);
    ~WebsocketDataTransmitter() override;

    void send_data(const nlohmann::json& json) override;
    void send_can_bus_state(const uint8_t &can_state) override;
    void send_log(const LogData& log_data) override;
    void send_alarm(const Alarm &alarm) override;
    void send_alarm_resolve(int16_t alarm_id) override;

    // Changes how often data is sent to the shore server (milliseconds)
    void set_data_send_rate(int data_send_rate_ms);

private:
    void on_websocket_message(const ix::WebSocketMessagePtr &msg);
    void publish_to_shore();
    void watchdog();

    // Each returns false if sending failed; the queued data is then kept for the next attempt.
    bool publish_data(bool ignore_empty);
    bool publish_can_bus_state();
    bool publish_alarms();
    bool publish_logs();
    bool send_json(const nlohmann::json &j);

    void raise_websocket_alarm(Faults fault);
    void clear_all_websocket_alarms();

    std::shared_ptr<AlarmPublisher> alarm_pub_;
    ix::WebSocket websocket_;
    rclcpp::Node::SharedPtr node_;
    WebsocketConfig config_;

    std::vector<LogData> logs_;
    std::vector<Alarm> alarms_;
    std::vector<int16_t> resolves_;
    nlohmann::json data_ = nlohmann::json::object();
    uint8_t can_bus_state_ = boat_data_interfaces::msg::CANBusStatus::OFFLINE;

    rclcpp::TimerBase::SharedPtr data_timer_;
    rclcpp::TimerBase::SharedPtr watchdog_timer_;

    // Written from the IXWebSocket thread, read from the ROS executor thread
    std::atomic<bool> connection_opened_ = false;
    std::atomic<bool> opened_initially_ = false;
    // Set when a connection opens: the next publish also sends data when it's empty
    std::atomic<bool> just_connected_ = false;
    // Set when a websocket alarm was raised, so they only get delatched when needed
    std::atomic<bool> websocket_alarm_raised_ = false;
};
