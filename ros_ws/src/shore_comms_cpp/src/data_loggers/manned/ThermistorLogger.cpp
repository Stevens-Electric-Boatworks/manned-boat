#include <utility>

#include "shore_comms_cpp/data_loggers/manned/ThermistorLogger.hpp"

namespace manned {

ThermistorLogger::ThermistorLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                   const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode,
                                   std::string data_name)
    : IDataLogger(data, transmitter, replay_mode), data_name_(std::move(data_name))
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void ThermistorLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({{data_name_, data.temp}});
}

}  // namespace manned
