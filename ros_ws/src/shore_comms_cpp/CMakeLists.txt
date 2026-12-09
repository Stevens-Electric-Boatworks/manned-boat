cmake_minimum_required(VERSION 3.8)
project(shore_comms_cpp)

if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()
set(shore_comms_cpp_srcs
        src/data_loggers/manned/CANBusStateLogger.cpp
        src/data_loggers/manned/MotorDataLogger.cpp
        src/data_loggers/BoatTimeLogger.cpp
        src/data_loggers/ROSOutLogger.cpp
        src/data_loggers/manned/AlarmsLogger.cpp
        src/data_loggers/manned/InletCoolantLogger.cpp
        src/data_loggers/manned/OutletCoolantLogger.cpp
        src/data_loggers/manned/GPSLogger.cpp
        src/data_loggers/manned/GPSVTGLogger.cpp
        src/data_loggers/manned/AlarmResolveLogger.cpp
        src/data_loggers/manned/GPSSatsLogger.cpp
        src/data_loggers/manned/GPSSatModeLogger.cpp
        src/data_loggers/CellLogger.cpp
        src/data_loggers/manned/BMSCellVoltageLogger.cpp
        src/data_loggers/manned/BMSPackSummaryLogger.cpp
        src/data_loggers/manned/BMSSOCSummaryLogger.cpp
        src/data_loggers/manned/BMSMcuSummaryLogger.cpp
        src/data_loggers/manned/ThermistorLogger.cpp
        src/data_loggers/SysUtilLogger.cpp
        src/data_transmitter/WebsocketDataTransmitter.cpp
        src/DataLoggers.cpp

        # unmanned
        src/data_loggers/unmanned/FCUImuLogger.cpp
        src/data_loggers/unmanned/GpsVelLogger.cpp
        src/data_loggers/unmanned/NavSatLogger.cpp

        # One file per message type: explicit ROSDataReceiver<T> instantiations
        src/data_receivers/instantiations/LogReceiver.cpp
        src/data_receivers/instantiations/TimeReceiver.cpp
        src/data_receivers/instantiations/CellDataReceiver.cpp
        src/data_receivers/instantiations/SysUtilDataReceiver.cpp

        # manned-only message types
        src/data_receivers/instantiations/manned/CANBusStatusReceiver.cpp
        src/data_receivers/instantiations/manned/CANMotorDataReceiver.cpp
        src/data_receivers/instantiations/manned/ShoreBoatAlarmReceiver.cpp
        src/data_receivers/instantiations/manned/InletCoolantDataReceiver.cpp
        src/data_receivers/instantiations/manned/OutletCoolantDataReceiver.cpp
        src/data_receivers/instantiations/manned/GPSDataReceiver.cpp
        src/data_receivers/instantiations/manned/GPSVTGDataReceiver.cpp
        src/data_receivers/instantiations/manned/GPSSVDataReceiver.cpp
        src/data_receivers/instantiations/manned/GPGSADataReceiver.cpp
        src/data_receivers/instantiations/manned/BMSCellVoltageReceiver.cpp
        src/data_receivers/instantiations/manned/BMSPackSummaryReceiver.cpp
        src/data_receivers/instantiations/manned/BMSSOCSummaryReceiver.cpp
        src/data_receivers/instantiations/manned/BMSMcuSummaryReceiver.cpp
        src/data_receivers/instantiations/manned/CANThermistorReceiver.cpp

        #unmanned
        src/data_receivers/instantiations/unmanned/FcuImuDataReceiver.cpp
        src/data_receivers/instantiations/unmanned/GpsVelDataReceiver.cpp
        src/data_receivers/instantiations/unmanned/NavSatDataReciever.cpp
)
set(USE_TLS ON CACHE BOOL "Enable TLS support for IXWebSocket")

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(boat_data_interfaces REQUIRED)
find_package(boat_common_libs_cpp REQUIRED)

add_subdirectory(${CMAKE_SOURCE_DIR}/../IXWebSocket IXWebSocket_build)

# Compile the sources once; both the node and the tests link against this
add_library(shore_comms_core STATIC ${shore_comms_cpp_srcs})
target_include_directories(shore_comms_core PUBLIC include/)
target_link_libraries(shore_comms_core
        PUBLIC
        rclcpp::rclcpp
        ${std_msgs_TARGETS}
        ${sensor_msgs_TARGETS}
        ${boat_data_interfaces_TARGETS}
        ${boat_common_libs_cpp_TARGETS}
        ${tf2_TARGETS}
        ixwebsocket
)

target_precompile_headers(shore_comms_core PRIVATE
        <vector>
        <string>
        <memory>
        <rclcpp/rclcpp.hpp>
        <ixwebsocket/IXWebSocket.h>
)

add_executable(shore src/shore_comms.cpp)
target_link_libraries(shore PRIVATE shore_comms_core)
target_precompile_headers(shore REUSE_FROM shore_comms_core)

install(TARGETS shore DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
    find_package(ament_cmake_gtest REQUIRED)
    find_package(ament_cmake_gmock REQUIRED)
    set(tests_libs
            test/mock/FakeDataTransmitter.cpp
    )
    set(tests
            test/data_loggers_test.cpp
            test/helpers_test.cpp
    )
    ament_add_gtest(${PROJECT_NAME}_test ${tests} ${tests_libs})
    target_include_directories(${PROJECT_NAME}_test PRIVATE test/include/)
    target_link_libraries(${PROJECT_NAME}_test shore_comms_core)
endif()

ament_package()
