#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <geometry_msgs/msg/twist_stamped.hpp>

class IDataTransmitter;

namespace unmanned {
    class GpsVelLogger : public IDataLogger<geometry_msgs::msg::TwistStamped> {
    using type = geometry_msgs::msg::TwistStamped;
    public:
        explicit GpsVelLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
        void on_data(type data) const;
    };

}  // namespace manned
