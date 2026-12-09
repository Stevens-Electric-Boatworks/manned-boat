// See include/shore_comms_cpp/data_receivers/ROSDataReceiver.hpp for why this exists.
#include "shore_comms_cpp/data_receivers/ROSDataReceiverImpl.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
template class ROSDataReceiver<geometry_msgs::msg::TwistStamped>;
