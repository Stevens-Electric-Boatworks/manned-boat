#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <sensor_msgs/msg/nav_sat_fix.hpp>

class IDataTransmitter;

namespace unmanned {
    class NavSatLogger : public IDataLogger<sensor_msgs::msg::NavSatFix> {
        using type = sensor_msgs::msg::NavSatFix;
    public:
        explicit NavSatLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
        void on_data(type data) const;
    };

}  // namespace manned
