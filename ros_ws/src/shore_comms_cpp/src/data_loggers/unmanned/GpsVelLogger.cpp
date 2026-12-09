#include <tf2/LinearMath/Quaternion.hpp>
#include "shore_comms_cpp/data_loggers/unmanned/GpsVelLogger.hpp"

namespace unmanned {

    GpsVelLogger::GpsVelLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                         const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
        : IDataLogger(data, transmitter, replay_mode)
    {
        data->set_callback([this](const type& data_msg)
        {
            on_data(data_msg);
        });
    }

    void GpsVelLogger::on_data(const type data) const
    {
        const auto l = data.twist.linear;
        this->data_transmitter->send_data({
            {"gps.speed", std::hypot(l.x, l.y, l.z)},
        });
    }

}  // namespace manned
