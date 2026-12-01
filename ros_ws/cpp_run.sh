#!/bin/bash
set -e
./cpp_bu    ild.sh
source install/setup.bash
ros2 launch launch/test_eboat_allnodes_cpp.yaml
