#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/gpssv_data.hpp>

namespace manned {

class GPSSatsLogger : public IDataLogger<boat_data_interfaces::msg::GPSSVData> {
public:
    using type = boat_data_interfaces::msg::GPSSVData;
    explicit GPSSatsLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};

}  // namespace manned
