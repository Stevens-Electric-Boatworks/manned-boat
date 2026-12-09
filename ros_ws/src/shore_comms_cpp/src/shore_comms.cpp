//
// Created by ishaan on 10/23/25.
//

#include <memory>
#include <geometry_msgs/msg/detail/twist_stamped__struct.hpp>

#include "rcl_interfaces/msg/log.hpp"
#include "shore_comms_cpp/DataLoggers.hpp"
#include "shore_comms_cpp/Helpers.hpp"
#include "shore_comms_cpp/data_loggers/manned/AlarmResolveLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/AlarmsLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSCellVoltageLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSMcuSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSPackSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSSOCSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/BoatTimeLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/CANBusStateLogger.hpp"
#include "shore_comms_cpp/data_loggers/CellLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSSatModeLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSSatsLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSVTGLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/MotorDataLogger.hpp"
#include "shore_comms_cpp/data_loggers/ROSOutLogger.hpp"
#include "shore_comms_cpp/data_loggers/SysUtilLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/ThermistorLogger.hpp"
#include "shore_comms_cpp/data_loggers/unmanned/FcuImuLogger.hpp"
#include "shore_comms_cpp/data_loggers/unmanned/GpsVelLogger.hpp"
#include "shore_comms_cpp/data_loggers/unmanned/NavSatLogger.hpp"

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

        if (boat_type != "manned" && boat_type != "unmanned")
        {
            RCLCPP_ERROR(this->get_logger(), "The boat type %s is not valid", boat_type.c_str());
            exit(1);
            return;
        }

        RCLCPP_INFO(this->get_logger(), "Using %s configuration", boat_type.c_str());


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
        this->log_data<rcl_interfaces::msg::Log, ROSOutLogger>(ros_out_topic);
        this->log_data<builtin_interfaces::msg::Time, BoatTimeLogger>("/boat_time");
        this->log_data<SysUtilData, SysUtilLogger>("/sys_utilization");
        this->log_data<CellData, CellLogger>("/cell");

        if (boat_type == "manned")
        {
            this->log_data<ShoreBoatAlarm, manned::AlarmsLogger>("/alarm/shore/publish");
            this->log_data<ShoreBoatAlarm, manned::AlarmResolveLogger>("/alarm/shore/delatch");
            this->log_data<GPSData, manned::GPSLogger>("/motion/gps");
            this->log_data<GPSSVData, manned::GPSSatsLogger>("/motion/sv");
            this->log_data<GPGSAData, manned::GPSSatModeLogger>("/motion/gsa");
            this->log_data<CANMotorData, manned::MotorDataLogger>("/motors/motorA", 10, manned::Motor::A);
            this->log_data<CANMotorData, manned::MotorDataLogger>("/motors/motorB", 10, manned::Motor::B);
            this->log_data<CANBusStatus, manned::CANBusStateLogger>("/motors/can_bus_state");

            this->log_data<BMSCellVoltage, manned::BMSCellVoltageLogger>("/bms/cell_voltage");
            this->log_data<BMSPackSummary, manned::BMSPackSummaryLogger>("/bms/pack_summary");
            this->log_data<BMSSOCSummary, manned::BMSSOCSummaryLogger>("/bms/soc_summary");
            this->log_data<BMSMcuSummary, manned::BMSMcuSummaryLogger>("/bms/mcu_summary");

            this->log_data<CANThermistor, manned::ThermistorLogger>("/can/cooling_temp", 10,
                                                                    std::string("cooling_temp"));
            this->log_data<CANThermistor, manned::ThermistorLogger>("/can/bms_thermistor", 10,
                                                                    std::string("booster_temp"));
            this->log_data<GPSVTGData, manned::GPSVTGLogger>("/motion/vtg");
        }
        if (boat_type == "unmanned")
        {
            this->log_data_mavros<sensor_msgs::msg::Imu, unmanned::FcuImuLogger>(
                "/imu/data");
            this->log_data_mavros<geometry_msgs::msg::TwistStamped, unmanned::GpsVelLogger>(
            "/global_position/raw/gps_vel");

            this->log_data_mavros<sensor_msgs::msg::NavSatFix, unmanned::NavSatLogger>("/global_position/global");
        }


        this->param_callback_handle = this->add_on_set_parameters_callback(
            [this](const std::vector<rclcpp::Parameter>& params) { return this->on_param_change(params); });

        RCLCPP_INFO(this->get_logger(), "Shore Node Initialization Complete");
    }

private:
    std::shared_ptr<DataLoggers> data_loggers;
    OnSetParametersCallbackHandle::SharedPtr param_callback_handle;


    template <typename T, typename L, typename... Args>
    void log_data_mavros(const std::string& topic_name, Args&&... logger_args)
    {
        this->log_data<T, L>(topic_name, rclcpp::QoS(rclcpp::KeepLast(5)).reliability(rclcpp::ReliabilityPolicy::BestEffort).durability(
            rclcpp::DurabilityPolicy::Volatile), logger_args...);
    }

    template <typename T, typename L, typename... Args>
    void log_data(const std::string& topic_name, const rclcpp::QoS& qos = 10, Args&&... logger_args)
    {
        this->data_loggers->addDataLogger<T, L>(topic_name, this->shared_from_this(), qos,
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
