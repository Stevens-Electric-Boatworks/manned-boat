#include "shore_comms_cpp/data_loggers/manned/MotorDataLogger.hpp"

namespace manned {

MotorDataLogger::MotorDataLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                 const std::shared_ptr<IDataTransmitter>& data_transmitter, const bool replay_mode,
                                 const Motor motor)
    : IDataLogger(data, data_transmitter, replay_mode), motor_(motor)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void MotorDataLogger::on_data(const type& data) const
{
    const std::string prefix = motor_ == Motor::A ? "motor_a." : "motor_b.";
    nlohmann::json j = {
        {prefix + "voltage", data.voltage},
        {prefix + "rpm", data.rpm},
        {prefix + "torque", data.torque},
        {prefix + "temp", data.motor_temp},
        {prefix + "current", data.current},
        {prefix + "power", data.power},
        {prefix + "enabled", data.enabled},
        {prefix + "current_limit_reason", data.current_limit_reason},
        {prefix + "current_limited", data.current_limited},
    };
    if (motor_ == Motor::A)
    {
        j["motors.throttle"] = data.throttle_percentage;
        j["motors.rpm"] = data.rpm;
    }
    else
    {
        j["motor_b.throttle_mv"] = data.throttle_mv;
    }
    this->data_transmitter->send_data(j);
}

}  // namespace manned
