#include "shore_comms_cpp/data_loggers/manned/GPSVTGLogger.hpp"

namespace manned {

GPSVTGLogger::GPSVTGLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                           const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void GPSVTGLogger::on_data(const type data) const
{
    this->data_transmitter->send_data({
        {"speed", data.speed},
        {"heading", data.true_track}
    });
}

}  // namespace manned
