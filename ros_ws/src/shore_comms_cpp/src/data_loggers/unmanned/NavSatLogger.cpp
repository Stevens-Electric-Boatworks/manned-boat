#include <shore_comms_cpp/data_loggers/unmanned/NavSatLogger.hpp>

#include <tf2/LinearMath/Quaternion.hpp>

namespace unmanned {

    NavSatLogger::NavSatLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                         const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
        : IDataLogger(data, transmitter, replay_mode)
    {
        data->set_callback([this](const type& data_msg)
        {
            on_data(data_msg);
        });
    }

    void NavSatLogger::on_data(const type data) const
    {
        if (data.status.status != 0)
        {
            return;
        }
        this->data_transmitter->send_data({
            {"lat", data.latitude},
            {"long", data.longitude},

        });
    }

}  // namespace manned
