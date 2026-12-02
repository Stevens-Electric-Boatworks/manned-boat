//
// Created by ishaan on 11/12/25.
//

#include "shore_comms_cpp/data_transmitter/WebsocketDataTransmitter.hpp"
#include "shore_comms_cpp/IDataTransmitter.h"
#include <chrono>

WebsocketDataTransmitter::WebsocketDataTransmitter(const rclcpp::Node::SharedPtr& node,
                                                   const WebsocketConfig& config)
    : node_(node), config_(config)
{
    this->alarm_pub_ = std::make_shared<AlarmPublisher>(this->node_);

    RCLCPP_INFO(node_->get_logger(), "Attempting to connect to the Shore Server via a Websocket at %s",
                config_.shore_uri.c_str());
    websocket_.setUrl(config_.shore_uri);
    websocket_.setMaxWaitBetweenReconnectionRetries(5000);
    websocket_.setOnMessageCallback([this](const ix::WebSocketMessagePtr& msg)
    {
        this->on_websocket_message(msg);
    });
    websocket_.start();

    set_data_send_rate(config_.data_send_rate_ms);
    watchdog_timer_ = node_->create_wall_timer(std::chrono::seconds(5), [this] { this->watchdog(); });
}

WebsocketDataTransmitter::~WebsocketDataTransmitter()
{
    // Stop the websocket thread before the members its callback uses are destroyed
    websocket_.stop();
}

void WebsocketDataTransmitter::set_data_send_rate(const int data_send_rate_ms)
{
    config_.data_send_rate_ms = data_send_rate_ms;
    if (data_timer_)
    {
        data_timer_->cancel();
    }
    data_timer_ = node_->create_wall_timer(std::chrono::milliseconds(data_send_rate_ms),
                                           [this] { this->publish_to_shore(); });
}

// Runs on the IXWebSocket thread
void WebsocketDataTransmitter::on_websocket_message(const ix::WebSocketMessagePtr& msg)
{
    switch (msg->type)
    {
    case ix::WebSocketMessageType::Open:
        {
            connection_opened_ = true;
            opened_initially_ = true;
            just_connected_ = true;

            const nlohmann::json ident = {
                {"type", "ident"},
                {"message", "boat"},
                {"boat_type", config_.boat_type}
            };
            websocket_.send(ident.dump());

            RCLCPP_INFO(node_->get_logger(), "Connected to the websocket at %s", config_.shore_uri.c_str());
            RCLCPP_INFO(node_->get_logger(), "Data will be sent every %dms", config_.data_send_rate_ms);
            // Always clear on connect, in case alarms were raised before this node started
            alarm_pub_->delatchAlarm(Faults::WEBSOCKET_CONNECTION_CLOSED);
            alarm_pub_->delatchAlarm(Faults::WEBSOCKET_INITIAL_CONNECTION_FAILURE);
            alarm_pub_->delatchAlarm(Faults::WEBSOCKET_IS_NOT_INITIALLY_OPENED_YET);
            alarm_pub_->delatchAlarm(Faults::WEBSOCKET_NOT_OPENED);
            websocket_alarm_raised_ = false;
            break;
        }
    case ix::WebSocketMessageType::Close:
        if (connection_opened_.exchange(false))
        {
            RCLCPP_ERROR(node_->get_logger(), "Websocket closed: %s", msg->closeInfo.reason.c_str());
            raise_websocket_alarm(Faults::WEBSOCKET_CONNECTION_CLOSED);
        }
        break;
    case ix::WebSocketMessageType::Error:
        connection_opened_ = false;
        RCLCPP_ERROR(node_->get_logger(), "Websocket error: %s", msg->errorInfo.reason.c_str());
        if (opened_initially_)
        {
            raise_websocket_alarm(Faults::WEBSOCKET_CONNECTION_CLOSED);
        }
        else
        {
            raise_websocket_alarm(Faults::WEBSOCKET_INITIAL_CONNECTION_FAILURE);
        }
        break;
    default:
        // Messages from the server, pings and pongs are not used
        break;
    }
}

void WebsocketDataTransmitter::watchdog()
{
    RCLCPP_DEBUG(node_->get_logger(), "[Websocket Watchdog] running callback");
    if (!opened_initially_)
    {
        RCLCPP_WARN(node_->get_logger(), "[Websocket Watchdog] Websocket is not opened yet...");
        raise_websocket_alarm(Faults::WEBSOCKET_IS_NOT_INITIALLY_OPENED_YET);
    }
    else if (!connection_opened_)
    {
        RCLCPP_ERROR(node_->get_logger(),
                     "[Websocket Watchdog] The node is not connected to the shore server via the websocket.");
        raise_websocket_alarm(Faults::WEBSOCKET_NOT_OPENED);
    }
}

void WebsocketDataTransmitter::raise_websocket_alarm(const Faults fault)
{
    websocket_alarm_raised_ = true;
    alarm_pub_->publishAlarm(fault);
}

void WebsocketDataTransmitter::clear_all_websocket_alarms()
{
    // Only send the delatch requests if something was actually raised
    if (!websocket_alarm_raised_.exchange(false))
    {
        return;
    }
    alarm_pub_->delatchAlarm(Faults::WEBSOCKET_CONNECTION_CLOSED);
    alarm_pub_->delatchAlarm(Faults::WEBSOCKET_INITIAL_CONNECTION_FAILURE);
    alarm_pub_->delatchAlarm(Faults::WEBSOCKET_IS_NOT_INITIALLY_OPENED_YET);
    alarm_pub_->delatchAlarm(Faults::WEBSOCKET_NOT_OPENED);
}

void WebsocketDataTransmitter::publish_to_shore()
{
    // While disconnected everything stays queued (data keeps its latest values)
    if (!connection_opened_)
    {
        return;
    }
    // Right after connecting, data is sent even if empty so the server gets the boat type
    const bool ignore_empty = !just_connected_.exchange(false);
    if (!publish_data(ignore_empty)) return;
    if (!publish_alarms()) return;
    if (!publish_logs()) return;
    publish_can_bus_state();
}

bool WebsocketDataTransmitter::send_json(const nlohmann::json& j)
{
    if (websocket_.send(j.dump()).success)
    {
        return true;
    }
    raise_websocket_alarm(Faults::WEBSOCKET_CONNECTION_CLOSED);
    return false;
}

void WebsocketDataTransmitter::send_data(const nlohmann::json& json)
{
    this->data_.merge_patch(json);
}

void WebsocketDataTransmitter::send_log(const LogData& log_data)
{
    this->logs_.push_back(log_data);
}

void WebsocketDataTransmitter::send_alarm(const Alarm& alarm)
{
    this->alarms_.push_back(alarm);
}

void WebsocketDataTransmitter::send_alarm_resolve(const int16_t alarm_id)
{
    this->resolves_.push_back(alarm_id);
}

void WebsocketDataTransmitter::send_can_bus_state(const uint8_t& can_state)
{
    this->can_bus_state_ = can_state;
}

bool WebsocketDataTransmitter::publish_data(const bool ignore_empty)
{
    if (data_.empty() && ignore_empty)
    {
        return true;
    }
    data_["boat_type"] = config_.boat_type;
    nlohmann::json j = {
        {"type", "data"},
        {"payload", data_}
    };
    if (config_.replay_mode)
    {
        j["replay"] = true;
    }
    if (!send_json(j))
    {
        return false;
    }
    data_ = nlohmann::json::object();
    return true;
}

bool WebsocketDataTransmitter::publish_can_bus_state()
{
    const nlohmann::json j = {
        {"type", "can_bus"},
        {"state", can_bus_state_}
    };
    return send_json(j);
}

bool WebsocketDataTransmitter::publish_logs()
{
    if (logs_.empty())
    {
        return true;
    }
    nlohmann::json payload = nlohmann::json::array();
    for (const auto& [timestamp, msg, filename, function, line, level, name] : logs_)
    {
        payload.push_back({
            {"timestamp", timestamp},
            {"msg", msg},
            {"file", filename},
            {"function", function},
            {"line", line},
            {"level", level},
            {"name", name},
        });
    }
    const nlohmann::json j = {{"type", "log"}, {"payload", payload}};
    if (!send_json(j))
    {
        // Keep the logs because they weren't sent
        return false;
    }
    clear_all_websocket_alarms();
    logs_.clear();
    return true;
}

bool WebsocketDataTransmitter::publish_alarms()
{
    // Resolves are sent first, and each is removed as soon as it has been sent
    while (!resolves_.empty())
    {
        const nlohmann::json j = {{"type", "alarm"}, {"action", "resolve"}, {"id", resolves_.front()}};
        if (!send_json(j))
        {
            return false;
        }
        resolves_.erase(resolves_.begin());
    }

    if (alarms_.empty())
    {
        return true;
    }
    for (const auto& [id, timestamp, message, type] : alarms_)
    {
        const nlohmann::json j = {
            {"type", "alarm"},
            {"action", "set"},
            {
                "payload", {
                    {"id", id},
                    {"timestamp", timestamp},
                    {"message", message},
                    {"type", type}
                }
            }
        };
        if (!send_json(j))
        {
            // Keep the alarms because they weren't sent
            return false;
        }
    }
    clear_all_websocket_alarms();
    alarms_.clear();
    return true;
}
