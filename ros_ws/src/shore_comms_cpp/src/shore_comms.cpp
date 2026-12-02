//
// Created by ishaan on 10/23/25.
//

#include <memory>

#include "builtin_interfaces/msg/time.hpp"
#include "rcl_interfaces/msg/log.hpp"
#include "shore_comms_cpp/DataLoggers.hpp"
#include "shore_comms_cpp/Helpers.hpp"
#include "shore_comms_cpp/data_loggers/AlarmResolveLogger.hpp"
#include "shore_comms_cpp/data_loggers/AlarmsLogger.hpp"
#include "shore_comms_cpp/data_loggers/BMSCellVoltageLogger.hpp"
#include "shore_comms_cpp/data_loggers/BMSMcuSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/BMSPackSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/BMSSOCSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/BoatTimeLogger.hpp"
#include "shore_comms_cpp/data_loggers/CANBusStateLogger.hpp"
#include "shore_comms_cpp/data_loggers/CellLogger.hpp"
#include "shore_comms_cpp/data_loggers/GPSLogger.hpp"
#include "shore_comms_cpp/data_loggers/GPSSatModeLogger.hpp"
#include "shore_comms_cpp/data_loggers/GPSSatsLogger.hpp"
#include "shore_comms_cpp/data_loggers/GPSVTGLogger.hpp"
#include "shore_comms_cpp/data_loggers/MotorDataLogger.hpp"
#include "shore_comms_cpp/data_loggers/ROSOutLogger.hpp"
#include "shore_comms_cpp/data_loggers/SysUtilLogger.hpp"
#include "shore_comms_cpp/data_loggers/ThermistorLogger.hpp"

using namespace boat_data_interfaces::msg;

class ShoreCommsNode : public rclcpp::Node
{
public:
    ShoreCommsNode() : Node("shore_comms_cpp")
    {
    }

    void init()
    {
        const bool replay_mode = declare_param("replay_mode", false, "Is the shore node trying to replay data?");
        const int data_send = declare_param(
            "data_send", 100, "How often shore_comms should send data to the shore server, in milliseconds.");
        const auto shore_uri = declare_param<std::string>(
            "shore_uri", "wss://shore.stevenseboat.org/api", "The websocket URI of the shore server.");
        const auto boat_type = declare_param<std::string>(
            "boat_type", "manned", R"(The type of boat reported to the shore server (e.g. "manned" or "unmanned").)");

        this->data_loggers = std::make_shared<DataLoggers>();
        this->data_loggers->set_replay_mode(replay_mode);
        this->data_loggers->use_websockets(this->shared_from_this(), WebsocketConfig{
                                               shore_uri, boat_type, data_send, replay_mode
                                           });

        std::string ros_out_topic = "/rosout";
        if (replay_mode)
        {
            RCLCPP_INFO(this->get_logger(), "The SHORE node is in replay mode. Now replaying log files from /logout");
            ros_out_topic = "/logout";
            this->data_loggers->send_log(LogData{
                get_time_from_msg(this->now()), "The shore node is in REPLAY MODE", "REPLAY MODE", "REPLAY MODE",
                67, 40, "REPLAY MODE"
            });
        }

        this->log_data<ShoreBoatAlarm, AlarmsLogger>("/alarm/shore/publish");
        this->log_data<ShoreBoatAlarm, AlarmResolveLogger>("/alarm/shore/delatch");
        this->log_data<rcl_interfaces::msg::Log, ROSOutLogger>(ros_out_topic);
        // Coolant sensors are currently disabled (same as the Python shore_comms node)
        // this->log_data<InletCoolantData, InletCoolantLogger>("/electrical/temp_sensors/in");
        // this->log_data<OutletCoolantData, OutletCoolantLogger>("/electrical/temp_sensors/out");
        this->log_data<GPSData, GPSLogger>("/motion/gps");
        this->log_data<GPSVTGData, GPSVTGLogger>("/motion/vtg");
        this->log_data<GPSSVData, GPSSatsLogger>("/motion/sv");
        this->log_data<GPGSAData, GPSSatModeLogger>("/motion/gsa");
        this->log_data<CellData, CellLogger>("/cell");
        this->log_data<CANMotorData, MotorDataLogger>("/motors/motorA", Motor::A);
        this->log_data<CANMotorData, MotorDataLogger>("/motors/motorB", Motor::B);
        this->log_data<CANBusStatus, CANBusStateLogger>("/motors/can_bus_state");

        this->log_data<BMSCellVoltage, BMSCellVoltageLogger>("/bms/cell_voltage");
        this->log_data<BMSPackSummary, BMSPackSummaryLogger>("/bms/pack_summary");
        this->log_data<BMSSOCSummary, BMSSOCSummaryLogger>("/bms/soc_summary");
        this->log_data<BMSMcuSummary, BMSMcuSummaryLogger>("/bms/mcu_summary");

        this->log_data<CANThermistor, ThermistorLogger>("/can/cooling_temp", std::string("cooling_temp"));
        this->log_data<CANThermistor, ThermistorLogger>("/can/bms_thermistor", std::string("booster_temp"));

        this->log_data<builtin_interfaces::msg::Time, BoatTimeLogger>("/boat_time");
        this->log_data<SysUtilData, SysUtilLogger>("/sys_utilization");

        this->param_callback_handle = this->add_on_set_parameters_callback(
            [this](const std::vector<rclcpp::Parameter>& params) { return this->on_param_change(params); });

        RCLCPP_INFO(this->get_logger(), "Shore Node Initialization Complete");
    }

private:
    std::shared_ptr<DataLoggers> data_loggers;
    OnSetParametersCallbackHandle::SharedPtr param_callback_handle;

    template <typename T, typename L, typename... Args>
    void log_data(const std::string& topic_name, Args&&... logger_args)
    {
        this->data_loggers->addDataLogger<T, L>(topic_name, this->shared_from_this(),
                                                std::forward<Args>(logger_args)...);
    }

    template <typename T>
    T declare_param(const std::string& name, const T& default_value, const std::string& description)
    {
        auto descriptor = rcl_interfaces::msg::ParameterDescriptor{};
        descriptor.description = description;
        return this->declare_parameter<T>(name, default_value, descriptor);
    }

    rcl_interfaces::msg::SetParametersResult on_param_change(const std::vector<rclcpp::Parameter>& params) const
    {
        rcl_interfaces::msg::SetParametersResult result;
        result.successful = true;
        for (const auto& param : params)
        {
            if (param.get_name() == "data_send")
            {
                const auto data_send = param.as_int();
                if (data_send <= 0)
                {
                    result.successful = false;
                    result.reason = "data_send must be greater than 0";
                    return result;
                }
                RCLCPP_INFO(this->get_logger(), "Data send rate was changed to %ldms via a parameter callback",
                            data_send);
                this->data_loggers->set_data_send_rate(static_cast<int>(data_send));
            }
            else if (param.get_name() != "use_sim_time")
            {
                // The other parameters are only read at startup
                RCLCPP_WARN(this->get_logger(), "Parameter '%s' only takes effect after restarting the node",
                            param.get_name().c_str());
            }
        }
        return result;
    }
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    const auto node = std::make_shared<ShoreCommsNode>();
    node->init();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
