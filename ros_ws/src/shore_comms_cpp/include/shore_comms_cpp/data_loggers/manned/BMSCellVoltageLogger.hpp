#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/bms_cell_voltage.hpp>

namespace manned {

class BMSCellVoltageLogger : public IDataLogger<boat_data_interfaces::msg::BMSCellVoltage> {
public:
    using type = boat_data_interfaces::msg::BMSCellVoltage;
    explicit BMSCellVoltageLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};

}  // namespace manned
