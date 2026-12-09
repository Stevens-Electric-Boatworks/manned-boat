#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <boat_data_interfaces/msg/can_motor_data.hpp>
#include <rclcpp/rclcpp.hpp>

namespace manned {

enum class Motor { A, B };

// Motor A also reports the overall motors.throttle and motors.rpm values;
// motor B reports its throttle in mV instead.
class MotorDataLogger : public IDataLogger<boat_data_interfaces::msg::CANMotorData> {
public:
    using type = boat_data_interfaces::msg::CANMotorData;
    explicit MotorDataLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool,
                             Motor motor);
    void on_data(const type &data) const;

private:
    Motor motor_;
};

}  // namespace manned
