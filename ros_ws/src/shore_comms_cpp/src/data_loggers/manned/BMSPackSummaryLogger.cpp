#include "shore_comms_cpp/data_loggers/manned/BMSPackSummaryLogger.hpp"

namespace manned {

BMSPackSummaryLogger::BMSPackSummaryLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                           const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void BMSPackSummaryLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({
        {"bms.pack_voltage_raw", data.pack_voltage_raw},
        {"bms.pack_current_raw", data.pack_current_raw}
    });
}

}  // namespace manned
