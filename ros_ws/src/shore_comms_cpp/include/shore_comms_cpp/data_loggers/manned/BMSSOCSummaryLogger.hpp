#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/bmssoc_summary.hpp>

namespace manned {

class BMSSOCSummaryLogger : public IDataLogger<boat_data_interfaces::msg::BMSSOCSummary> {
public:
    using type = boat_data_interfaces::msg::BMSSOCSummary;
    explicit BMSSOCSummaryLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};

}  // namespace manned
