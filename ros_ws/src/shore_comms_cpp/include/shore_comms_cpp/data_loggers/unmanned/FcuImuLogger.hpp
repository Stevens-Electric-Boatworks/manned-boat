#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <sensor_msgs/msg/imu.hpp>

class IDataTransmitter;

namespace unmanned {
    using type = sensor_msgs::msg::Imu;
    class FcuImuLogger : public IDataLogger<type> {
    public:
        explicit FcuImuLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
        void on_data(type data) const;
    };

}  // namespace manned
