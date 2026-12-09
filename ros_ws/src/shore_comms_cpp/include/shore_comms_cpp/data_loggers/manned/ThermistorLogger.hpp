#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/can_thermistor.hpp>

namespace manned {

// Sends the temperature under the given data name (e.g. "cooling_temp" or "booster_temp")
class ThermistorLogger : public IDataLogger<boat_data_interfaces::msg::CANThermistor> {
public:
    using type = boat_data_interfaces::msg::CANThermistor;
    explicit ThermistorLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool,
                             std::string data_name);
    void on_data(const type &data) const;

private:
    std::string data_name_;
};

}  // namespace manned
