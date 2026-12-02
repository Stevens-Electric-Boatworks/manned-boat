#include "shore_comms_cpp/data_loggers/SysUtilLogger.hpp"

SysUtilLogger::SysUtilLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                             const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
    : IDataLogger(data, transmitter, replay_mode)
{
    data->set_callback([this](const type& data_msg)
    {
        on_data(data_msg);
    });
}

void SysUtilLogger::on_data(const type& data) const
{
    // Memory and disk sizes arrive in MB; the shore server expects bytes
    constexpr int64_t bytes_per_mb = 1000000;
    this->data_transmitter->send_data({
        {"rpi.cpu.currentLoad", data.cpu_percent},
        {"rpi.cpu.speed", data.cpu_freq / 1000},
        {"rpi.cpu.temp", data.cpu_temp},
        {"rpi.memory.total", data.total_mem * bytes_per_mb},
        {"rpi.memory.used", data.current_mem * bytes_per_mb},
        {"rpi.memory.percent", data.percent_mem},
        {"rpi.disk.total", data.disk_total * bytes_per_mb},
        {"rpi.disk.used", data.disk_used * bytes_per_mb},
        {"rpi.net.tx_mb", data.tx_mb},
        {"rpi.net.rx_mb", data.rx_mb}
    });
}
