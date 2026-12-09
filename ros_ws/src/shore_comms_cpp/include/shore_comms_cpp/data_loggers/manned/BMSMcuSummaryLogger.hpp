#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/bms_mcu_summary.hpp>

namespace manned {

class BMSMcuSummaryLogger : public IDataLogger<boat_data_interfaces::msg::BMSMcuSummary> {
public:
    using type = boat_data_interfaces::msg::BMSMcuSummary;
    explicit BMSMcuSummaryLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};

}  // namespace manned
