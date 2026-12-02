#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/cell_data.hpp>

class CellLogger : public IDataLogger<boat_data_interfaces::msg::CellData> {
public:
    using type = boat_data_interfaces::msg::CellData;
    explicit CellLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};
