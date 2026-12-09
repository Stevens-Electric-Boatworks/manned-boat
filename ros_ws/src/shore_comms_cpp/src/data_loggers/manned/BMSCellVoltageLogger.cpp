#include "shore_comms_cpp/data_loggers/manned/BMSCellVoltageLogger.hpp"

namespace manned {

BMSCellVoltageLogger::BMSCellVoltageLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                           const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void BMSCellVoltageLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({
        {"bms.cell_voltage_high", data.high},
        {"bms.cell_voltage_low", data.low},
        {"bms.cell_voltage_mean", data.mean}
    });
}

}  // namespace manned
