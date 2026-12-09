#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/shore_boat_alarm.hpp>

namespace manned {

// Sent to the shore server when an alarm is delatched (from /alarm/shore/delatch)
class AlarmResolveLogger : public IDataLogger<boat_data_interfaces::msg::ShoreBoatAlarm> {
public:
    using type = boat_data_interfaces::msg::ShoreBoatAlarm;
    explicit AlarmResolveLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};

}  // namespace manned
