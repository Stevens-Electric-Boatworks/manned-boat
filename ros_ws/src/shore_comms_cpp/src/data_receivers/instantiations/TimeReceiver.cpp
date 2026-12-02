// Explicit instantiation of ROSDataReceiver for builtin_interfaces::msg::Time.
// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "builtin_interfaces/msg/time.hpp"

template class ROSDataReceiver<builtin_interfaces::msg::Time>;
