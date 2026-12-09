#include "shore_comms_cpp/data_loggers/manned/GPSSatModeLogger.hpp"

namespace manned {

GPSSatModeLogger::GPSSatModeLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                   const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void GPSSatModeLogger::on_data(const type& data) const
{
    this->data_transmitter->send_data({
        {
            "sat_mode", {
                {"op_mode", data.op_mode},
                {"mode", data.mode},
                {"prn", data.prn},
                {"pdop", data.pdop},
                {"hdop", data.hdop},
                {"vdop", data.vdop},
                {"system_id", data.system_id}
            }
        }
    });
}

}  // namespace manned
