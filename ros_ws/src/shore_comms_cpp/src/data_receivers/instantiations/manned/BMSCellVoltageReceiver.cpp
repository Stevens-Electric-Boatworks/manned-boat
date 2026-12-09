// Explicit instantiation of ROSDataReceiver for boat_data_interfaces::msg::BMSCellVoltage.
// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "boat_data_interfaces/msg/bms_cell_voltage.hpp"

template class ROSDataReceiver<boat_data_interfaces::msg::BMSCellVoltage>;
