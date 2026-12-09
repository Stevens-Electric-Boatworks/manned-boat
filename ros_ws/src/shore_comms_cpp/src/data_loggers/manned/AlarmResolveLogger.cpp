#include "shore_comms_cpp/data_loggers/manned/AlarmResolveLogger.hpp"

namespace manned {

AlarmResolveLogger::AlarmResolveLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                       const std::shared_ptr<IDataTransmitter>& transmitter, bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void AlarmResolveLogger::on_data(const type& data) const
{
    this->data_transmitter->send_alarm_resolve(data.error_code);
}

}  // namespace manned
