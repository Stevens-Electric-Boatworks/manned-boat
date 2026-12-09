#include "shore_comms_cpp/data_loggers/manned/BMSSOCSummaryLogger.hpp"

namespace manned {

BMSSOCSummaryLogger::BMSSOCSummaryLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                         const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void BMSSOCSummaryLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({
        {"bms.soc_percent", data.soc_percent},
        {"bms.pack_kwhr", data.pack_kwhr},
        {"bms.max_kwhr", data.max_kwhr}
    });
}

}  // namespace manned
