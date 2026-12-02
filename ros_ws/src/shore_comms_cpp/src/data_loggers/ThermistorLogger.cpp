#include "shore_comms_cpp/data_loggers/ThermistorLogger.hpp"

ThermistorLogger::ThermistorLogger(const std::shared_ptr<IDataReceiver<type> > &data,
                                   const std::shared_ptr<IDataTransmitter> &transmitter, bool replay_mode,
                                   const std::string &data_name)
    : IDataLogger(data, transmitter, replay_mode), data_name_(data_name) {
    data->set_callback([this](const type &data_msg) {
        on_data(data_msg);
    });
}

void ThermistorLogger::on_data(const type &data) const {
    this->data_transmitter->send_data({{data_name_, data.temp}});
}
