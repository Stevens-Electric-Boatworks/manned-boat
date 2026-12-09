// Explicit instantiation of ROSDataReceiver for rcl_interfaces::msg::Log.
// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "rcl_interfaces/msg/log.hpp"

template class ROSDataReceiver<rcl_interfaces::msg::Log>;
