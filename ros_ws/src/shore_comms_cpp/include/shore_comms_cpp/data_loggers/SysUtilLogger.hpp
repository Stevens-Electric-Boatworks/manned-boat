#pragma once

#include "shore_comms_cpp/IDataLogger.hpp"
#include "shore_comms_cpp/IDataReceiver.hpp"
#include <memory>
#include <string>
#include <boat_data_interfaces/msg/sys_util_data.hpp>

class SysUtilLogger : public IDataLogger<boat_data_interfaces::msg::SysUtilData> {
public:
    using type = boat_data_interfaces::msg::SysUtilData;
    explicit SysUtilLogger(const std::shared_ptr<IDataReceiver<type>>&, const std::shared_ptr<IDataTransmitter>&, bool);
    void on_data(const type &data) const;
};
