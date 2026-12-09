// Explicit instantiation of ROSDataReceiver for boat_data_interfaces::msg::SysUtilData.
// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "boat_data_interfaces/msg/sys_util_data.hpp"

template class ROSDataReceiver<boat_data_interfaces::msg::SysUtilData>;
