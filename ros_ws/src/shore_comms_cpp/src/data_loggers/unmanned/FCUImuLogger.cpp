#include <tf2/LinearMath/Quaternion.hpp>
#include <tf2/LinearMath/Matrix3x3.hpp>

#include "shore_comms_cpp/data_loggers/unmanned/FcuImuLogger.hpp"
namespace unmanned {

    FcuImuLogger::FcuImuLogger(const std::shared_ptr<IDataReceiver<type>>& data,
                         const std::shared_ptr<IDataTransmitter>& transmitter, const bool replay_mode)
        : IDataLogger(data, transmitter, replay_mode)
    {
        data->set_callback([this](const type& data_msg)
        {
            on_data(data_msg);
        });
    }

    void FcuImuLogger::on_data(const type data) const
    {
        const tf2::Quaternion q{data.orientation.x, data.orientation.y, data.orientation.z, data.orientation.w};
        const tf2::Matrix3x3 m(q);
        double roll_rad, pitch_rad, yaw_rad;
        m.getRPY(roll_rad, pitch_rad, yaw_rad);

        double roll_deg = roll_rad * (180.0 / M_PI);
        double pitch_deg = pitch_rad * (180.0 / M_PI);
        double yaw_deg = yaw_rad * (180.0 / M_PI);

        printf("Outputting the imu data");

        this->data_transmitter->send_data({
            {"imu.roll", roll_deg},
            {"imu.pitch", pitch_deg},
            {"imu.yaw", yaw_deg},
        });
    }

}  // namespace manned
