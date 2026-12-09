#include "shore_comms_cpp/data_loggers/manned/GPSSatsLogger.hpp"

namespace manned {

GPSSatsLogger::GPSSatsLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                             const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void GPSSatsLogger::on_data(const type& data) const
{
    nlohmann::json sats = nlohmann::json::array();
    for (const auto& sat : data.sats)
    {
        sats.push_back({
            {"prn", sat.prn},
            {"elev", sat.elev},
            {"azimuth", sat.azimuth},
            {"snr", sat.snr}
        });
    }
    this->data_transmitter->send_data({{"sats", sats}});
}

}  // namespace manned
