cmake_minimum_required(VERSION 3.8)
project(shore_comms_cpp)

if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()
set(shore_comms_cpp_srcs
        src/data_loggers/CANBusStateLogger.cpp
        src/data_loggers/MotorDataLogger.cpp
        src/data_loggers/BoatTimeLogger.cpp
        src/data_loggers/ROSOutLogger.cpp
        src/data_loggers/AlarmsLogger.cpp
        src/data_loggers/InletCoolantLogger.cpp
        src/data_loggers/OutletCoolantLogger.cpp
        src/data_loggers/GPSLogger.cpp
        src/data_loggers/GPSVTGLogger.cpp
        src/data_loggers/AlarmResolveLogger.cpp
        src/data_loggers/GPSSatsLogger.cpp
        src/data_loggers/GPSSatModeLogger.cpp
        src/data_loggers/CellLogger.cpp
        src/data_loggers/BMSCellVoltageLogger.cpp
        src/data_loggers/BMSPackSummaryLogger.cpp
        src/data_loggers/BMSSOCSummaryLogger.cpp
        src/data_loggers/BMSMcuSummaryLogger.cpp
        src/data_loggers/ThermistorLogger.cpp
        src/data_loggers/SysUtilLogger.cpp
        src/data_transmitter/WebsocketDataTransmitter.cpp
        src/DataLoggers.cpp

        # One file per message type: explicit ROSDataReceiver<T> instantiations
        src/data_receivers/instantiations/LogReceiver.cpp
        src/data_receivers/instantiations/TimeReceiver.cpp
        src/data_receivers/instantiations/CANBusStatusReceiver.cpp
        src/data_receivers/instantiations/CANMotorDataReceiver.cpp
        src/data_receivers/instantiations/ShoreBoatAlarmReceiver.cpp
        src/data_receivers/instantiations/InletCoolantDataReceiver.cpp
        src/data_receivers/instantiations/OutletCoolantDataReceiver.cpp
        src/data_receivers/instantiations/GPSDataReceiver.cpp
        src/data_receivers/instantiations/GPSVTGDataReceiver.cpp
        src/data_receivers/instantiations/GPSSVDataReceiver.cpp
        src/data_receivers/instantiations/GPGSADataReceiver.cpp
        src/data_receivers/instantiations/CellDataReceiver.cpp
        src/data_receivers/instantiations/BMSCellVoltageReceiver.cpp
        src/data_receivers/instantiations/BMSPackSummaryReceiver.cpp
        src/data_receivers/instantiations/BMSSOCSummaryReceiver.cpp
        src/data_receivers/instantiations/BMSMcuSummaryReceiver.cpp
        src/data_receivers/instantiations/CANThermistorReceiver.cpp
        src/data_receivers/instantiations/SysUtilDataReceiver.cpp
)
set(USE_TLS ON CACHE BOOL "Enable TLS support for IXWebSocket")

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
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
        ${boat_data_interfaces_TARGETS}
        ${boat_common_libs_cpp_TARGETS}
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
