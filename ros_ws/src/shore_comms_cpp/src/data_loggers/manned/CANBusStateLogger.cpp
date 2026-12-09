#include "shore_comms_cpp/data_loggers/manned/CANBusStateLogger.hpp"

namespace manned {

CANBusStateLogger::CANBusStateLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                                     const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void CANBusStateLogger::on_data(const type data) const
{
    this->data_transmitter->send_can_bus_state(data.bus_state);
}

}  // namespace manned
