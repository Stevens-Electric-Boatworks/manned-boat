// Explicit instantiation of ROSDataReceiver for boat_data_interfaces::msg::ShoreBoatAlarm.
// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "boat_data_interfaces/msg/shore_boat_alarm.hpp"

template class ROSDataReceiver<boat_data_interfaces::msg::ShoreBoatAlarm>;
