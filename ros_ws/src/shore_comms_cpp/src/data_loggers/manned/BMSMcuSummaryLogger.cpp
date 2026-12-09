#include "shore_comms_cpp/data_loggers/manned/BMSMcuSummaryLogger.hpp"

namespace manned {

BMSMcuSummaryLogger::BMSMcuSummaryLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                         const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void BMSMcuSummaryLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({
        {"bms.charge_state", data.charge_state},
        {"bms.alerts", data.alerts},
        {"bms.plug_state", data.plug_state}
    });
}

}  // namespace manned
