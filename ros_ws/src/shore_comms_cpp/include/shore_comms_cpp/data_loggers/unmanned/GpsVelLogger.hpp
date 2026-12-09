#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <geometry_msgs/msg/detail/twist_stamped__struct.hpp>

class IDataTransmitter;

namespace unmanned {
    using type = geometry_msgs::msg::TwistStamped;
    class GpsVelLogger : public IDataLogger<type> {
    public:
        explicit GpsVelLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
        void on_data(type data) const;
    };

}  // namespace manned
