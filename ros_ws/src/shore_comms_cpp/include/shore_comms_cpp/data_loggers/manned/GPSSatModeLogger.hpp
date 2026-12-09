#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/gpgsa_data.hpp>

namespace manned {

class GPSSatModeLogger : public IDataLogger<boat_data_interfaces::msg::GPGSAData> {
public:
    using type = boat_data_interfaces::msg::GPGSAData;
    explicit GPSSatModeLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};

}  // namespace manned
