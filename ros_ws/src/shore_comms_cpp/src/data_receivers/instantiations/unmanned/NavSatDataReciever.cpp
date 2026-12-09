// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include <sensor_msgs/msg/nav_sat_fix.hpp>
template class ROSDataReceiver<sensor_msgs::msg::NavSatFix>;
