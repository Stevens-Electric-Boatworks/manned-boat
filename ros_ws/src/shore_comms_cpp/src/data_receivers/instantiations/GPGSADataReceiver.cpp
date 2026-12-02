// Explicit instantiation of ROSDataReceiver for boat_data_interfaces::msg::GPGSAData.
// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "boat_data_interfaces/msg/gpgsa_data.hpp"

template class ROSDataReceiver<boat_data_interfaces::msg::GPGSAData>;
