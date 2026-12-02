#include "shore_comms_cpp/data_loggers/CellLogger.hpp"

CellLogger::CellLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                       const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void CellLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({
        {
            "cell", {
                {"network", data.network},
                {"technology", data.technology},
                {"bars", data.bars},
                {"rsrp", data.rsrp},
                {"rsrq", data.rsrq},
                {"reg_status", data.reg_status},
                {"ip_addr", data.ip_addr},
                {"apn", data.apn},
                {"pin_status", data.pin_status}
            }
        }
    });
}
