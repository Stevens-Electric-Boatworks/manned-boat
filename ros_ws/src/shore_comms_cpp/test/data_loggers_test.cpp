//
// Created by ishaan on 11/17/25.
//

#include <gtest/gtest.h>

#include "shore_comms_cpp_test/mock/FakeDataReceiver.hpp"
#include "shore_comms_cpp_test/mock/FakeDataTransmitter.hpp"
#include "shore_comms_cpp/data_loggers/manned/MotorDataLogger.hpp"
#include "boat_data_interfaces/msg/can_motor_data.hpp"
#include "shore_comms_cpp/Helpers.hpp"
#include "shore_comms_cpp/data_loggers/manned/AlarmsLogger.hpp"
#include "shore_comms_cpp/data_loggers/BoatTimeLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/CANBusStateLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSVTGLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/InletCoolantLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/OutletCoolantLogger.hpp"
#include "shore_comms_cpp/data_loggers/ROSOutLogger.hpp"
#include "shore_comms_cpp_test/LoggerTestHelper.hpp"
#include "shore_comms_cpp/data_loggers/manned/AlarmResolveLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSCellVoltageLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSMcuSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSPackSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/BMSSOCSummaryLogger.hpp"
#include "shore_comms_cpp/data_loggers/CellLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSSatModeLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/GPSSatsLogger.hpp"
#include "shore_comms_cpp/data_loggers/SysUtilLogger.hpp"
#include "shore_comms_cpp/data_loggers/manned/ThermistorLogger.hpp"

using namespace boat_data_interfaces::msg;

builtin_interfaces::msg::Time create_test_time_msg() {
    auto msg = builtin_interfaces::msg::Time();
    msg.nanosec = 508282839;
    msg.sec = 2717281;
    return msg;
}

boat_data_interfaces::msg::CANMotorData create_test_motor_msg() {
    auto msg = boat_data_interfaces::msg::CANMotorData();
    msg.current = 500;
    msg.motor_temp = 30;
    msg.power = 52;
    msg.rpm = 90;
    msg.throttle_mv = 5;
    msg.voltage = 51;
    msg.torque = 92;
    msg.throttle_percentage = 12;
    msg.enabled = true;
    msg.current_limit_reason = 3;
    msg.current_limited = true;
    return msg;
}

TEST(shore_comms_cpp, motor_a_logger_test) {
    const auto motor_logger = LoggerTestHelper<boat_data_interfaces::msg::CANMotorData, manned::MotorDataLogger>(
        false, manned::Motor::A);
    motor_logger.rec->on_data(create_test_motor_msg());
    motor_logger.transmitter->assert_has_data({
        {"motor_a.voltage", 51},
        {"motors.throttle", 12},
        {"motor_a.rpm", 90},
        {"motors.rpm", 90},
        {"motor_a.torque", 92},
        {"motor_a.temp", 30},
        {"motor_a.current", 500},
        {"motor_a.power", 52},
        {"motor_a.enabled", true},
        {"motor_a.current_limit_reason", 3},
        {"motor_a.current_limited", true}
    });
}

TEST(shore_comms_cpp, motor_b_logger_test) {
    const auto motor_logger = LoggerTestHelper<boat_data_interfaces::msg::CANMotorData, manned::MotorDataLogger>(
        false, manned::Motor::B);
    motor_logger.rec->on_data(create_test_motor_msg());
    motor_logger.transmitter->assert_has_data({
        {"motor_b.voltage", 51},
        {"motor_b.throttle_mv", 5},
        {"motor_b.rpm", 90},
        {"motor_b.torque", 92},
        {"motor_b.temp", 30},
        {"motor_b.current", 500},
        {"motor_b.power", 52},
        {"motor_b.enabled", true},
        {"motor_b.current_limit_reason", 3},
        {"motor_b.current_limited", true}
    });
}

TEST(shore_comms_cpp, boat_time_logger_test) {
    const auto time_logger = LoggerTestHelper<builtin_interfaces::msg::Time, BoatTimeLogger>(false);
    auto msg = create_test_time_msg();
    time_logger.rec->on_data(msg);
    time_logger.transmitter->assert_has_data({
        {"boat_time", get_time_from_msg(msg)}
    });
}

TEST(shore_comms_cpp, can_bus_status_logger_test) {
    const auto can_state_logger = LoggerTestHelper<boat_data_interfaces::msg::CANBusStatus, manned::CANBusStateLogger>(false);
    auto msg = boat_data_interfaces::msg::CANBusStatus();
    msg.bus_state = boat_data_interfaces::msg::CANBusStatus::ONLINE;
    can_state_logger.rec->on_data(msg);
    can_state_logger.transmitter->assert_has_can_status(boat_data_interfaces::msg::CANBusStatus::ONLINE);
}

TEST(shore_comms_cpp, gps_vtg_logger_test) {
    const auto can_state_logger = LoggerTestHelper<boat_data_interfaces::msg::GPSVTGData, manned::GPSVTGLogger>(false);
    auto msg = boat_data_interfaces::msg::GPSVTGData();
    msg.speed = -5;
    msg.true_track = 97;
    can_state_logger.rec->on_data(msg);
    can_state_logger.transmitter->assert_has_data({
        {"speed", -5},
        {"heading", 97}
    });
}

TEST(shore_comms_cpp, gps_logger_test) {
    const auto gps_logger = LoggerTestHelper<boat_data_interfaces::msg::GPSData, manned::GPSLogger>(false);
    auto msg = boat_data_interfaces::msg::GPSData();
    msg.lat = -27.2712636;
    msg.lon = 17.283127129;
    gps_logger.rec->on_data(msg);
    gps_logger.transmitter->assert_has_data({
        {"lat", msg.lat},
        {"long", msg.lon}
    });
}

TEST(shore_comms_cpp, inlet_coolant_logger_test) {
    const auto inlet_logger = LoggerTestHelper<boat_data_interfaces::msg::InletCoolantData, manned::InletCoolantLogger>(false);
    auto msg = boat_data_interfaces::msg::InletCoolantData();
    msg.inlet_temp = 27.273;
    inlet_logger.rec->on_data(msg);
    inlet_logger.transmitter->assert_has_data({
        {"inlet_temp", msg.inlet_temp},
    });
}

TEST(shore_comms_cpp, outlet_coolant_logger_test) {
    const auto outlet_logger = LoggerTestHelper<boat_data_interfaces::msg::OutletCoolantData,
        manned::OutletCoolantLogger>(false);
    auto msg = boat_data_interfaces::msg::OutletCoolantData();
    msg.outlet_temp = 83.273;
    outlet_logger.rec->on_data(msg);
    outlet_logger.transmitter->assert_has_data({
        {"outlet_temp", msg.outlet_temp},
    });
}

TEST(shore_comms_cpp, alarms_publisher_test) {
    const auto boat_alarm_logger = LoggerTestHelper<boat_data_interfaces::msg::ShoreBoatAlarm, manned::AlarmsLogger>(false);
    auto msg = boat_data_interfaces::msg::ShoreBoatAlarm();
    msg.error_code = 5;
    msg.message = "USB Port 5 has failed!";
    msg.severity = "FAULT";
    msg.timestamp = create_test_time_msg();
    boat_alarm_logger.rec->on_data(msg);

    auto alarm1 = Alarm();
    alarm1.timestamp = get_time_from_msg(create_test_time_msg());
    alarm1.id = 5;
    alarm1.message = "USB Port 5 has failed!";
    alarm1.type = "FAULT";
    

    boat_alarm_logger.transmitter->assert_has_alarm(alarm1, 1);
}

TEST(shore_comms_cpp, logger_publisher_test) {
    const auto log_logger = LoggerTestHelper<rcl_interfaces::msg::Log, ROSOutLogger>(false);
    auto msg = rcl_interfaces::msg::Log();
    msg.file = "/src/mkail";
    msg.msg = "This is an example log message";
    msg.function = "test_method";
    msg.line = 67;
    msg.name = "TestLogger";
    msg.stamp = create_test_time_msg();
    msg.level = 40;
    log_logger.rec->on_data(msg);

    auto log1 = LogData();
    log1.filename = "/src/mkail";
    log1.msg = "This is an example log message";
    log1.function = "test_method";
    log1.line = 67;
    log1.timestamp = get_time_from_msg(create_test_time_msg());
    log1.level = 40;
    log1.name = "TestLogger";
    log_logger.transmitter->assert_has_log(log1, 1);
}


TEST(shore_comms_cpp, can_bus_status_sends_no_data_test) {
    const auto logger = LoggerTestHelper<CANBusStatus, manned::CANBusStateLogger>(false);
    auto msg = CANBusStatus();
    msg.bus_state = CANBusStatus::TESTING;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data(nlohmann::json());
}

TEST(shore_comms_cpp, alarm_resolve_logger_test) {
    const auto logger = LoggerTestHelper<ShoreBoatAlarm, manned::AlarmResolveLogger>(false);
    auto msg = ShoreBoatAlarm();
    msg.error_code = 12;
    logger.rec->on_data(msg);
    msg.error_code = 4;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_resolves({12, 4});
}

TEST(shore_comms_cpp, gps_sats_logger_test) {
    const auto logger = LoggerTestHelper<GPSSVData, manned::GPSSatsLogger>(false);
    auto msg = GPSSVData();
    auto sat = Satellite();
    sat.prn = 7;
    sat.elev = 45;
    sat.azimuth = 180;
    sat.snr = 38;
    msg.sats.push_back(sat);
    sat.prn = 9;
    sat.snr = 21;
    msg.sats.push_back(sat);
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"sats", {
            {{"prn", 7}, {"elev", 45}, {"azimuth", 180}, {"snr", 38}},
            {{"prn", 9}, {"elev", 45}, {"azimuth", 180}, {"snr", 21}}
        }}
    });
}

TEST(shore_comms_cpp, gps_sats_logger_empty_test) {
    const auto logger = LoggerTestHelper<GPSSVData, manned::GPSSatsLogger>(false);
    logger.rec->on_data(GPSSVData());
    logger.transmitter->assert_has_data({{"sats", nlohmann::json::array()}});
}

TEST(shore_comms_cpp, gps_sat_mode_logger_test) {
    const auto logger = LoggerTestHelper<GPGSAData, manned::GPSSatModeLogger>(false);
    auto msg = GPGSAData();
    msg.op_mode = "A";
    msg.mode = 3;
    msg.prn = {4, 7, 9};
    msg.pdop = 1.5f;
    msg.hdop = 0.75f;
    msg.vdop = 1.25f;
    msg.system_id = 1;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"sat_mode", {
            {"op_mode", "A"},
            {"mode", 3},
            {"prn", {4, 7, 9}},
            {"pdop", 1.5f},
            {"hdop", 0.75f},
            {"vdop", 1.25f},
            {"system_id", 1}
        }}
    });
}

TEST(shore_comms_cpp, cell_logger_test) {
    const auto logger = LoggerTestHelper<CellData, CellLogger>(false);
    auto msg = CellData();
    msg.network = "AT&T";
    msg.technology = "LTE";
    msg.bars = 3;
    msg.rsrp = -95;
    msg.rsrq = -11;
    msg.reg_status = 1;
    msg.ip_addr = "10.0.0.2";
    msg.apn = "broadband";
    msg.pin_status = "READY";
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"cell", {
            {"network", "AT&T"},
            {"technology", "LTE"},
            {"bars", 3},
            {"rsrp", -95},
            {"rsrq", -11},
            {"reg_status", 1},
            {"ip_addr", "10.0.0.2"},
            {"apn", "broadband"},
            {"pin_status", "READY"}
        }}
    });
}

TEST(shore_comms_cpp, bms_cell_voltage_logger_test) {
    const auto logger = LoggerTestHelper<BMSCellVoltage, manned::BMSCellVoltageLogger>(false);
    auto msg = BMSCellVoltage();
    msg.high = 42;
    msg.low = -3;
    msg.mean = 37;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"bms.cell_voltage_high", 42},
        {"bms.cell_voltage_low", -3},
        {"bms.cell_voltage_mean", 37}
    });
}

TEST(shore_comms_cpp, bms_pack_summary_logger_test) {
    const auto logger = LoggerTestHelper<BMSPackSummary, manned::BMSPackSummaryLogger>(false);
    auto msg = BMSPackSummary();
    msg.pack_voltage_raw = 52.5f;
    msg.pack_current_raw = -12.25f;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"bms.pack_voltage_raw", 52.5f},
        {"bms.pack_current_raw", -12.25f}
    });
}

TEST(shore_comms_cpp, bms_soc_summary_logger_test) {
    const auto logger = LoggerTestHelper<BMSSOCSummary, manned::BMSSOCSummaryLogger>(false);
    auto msg = BMSSOCSummary();
    msg.soc_percent = 87.5f;
    msg.pack_kwhr = 12;
    msg.max_kwhr = 15;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"bms.soc_percent", 87.5f},
        {"bms.pack_kwhr", 12},
        {"bms.max_kwhr", 15}
    });
}

TEST(shore_comms_cpp, bms_mcu_summary_logger_test) {
    const auto logger = LoggerTestHelper<BMSMcuSummary, manned::BMSMcuSummaryLogger>(false);
    auto msg = BMSMcuSummary();
    msg.charge_state = 2;
    msg.alerts = -1;
    msg.plug_state = 1;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"bms.charge_state", 2},
        {"bms.alerts", -1},
        {"bms.plug_state", 1}
    });
}

TEST(shore_comms_cpp, thermistor_logger_test) {
    const auto cooling = LoggerTestHelper<CANThermistor, manned::ThermistorLogger>(false, std::string("cooling_temp"));
    const auto booster = LoggerTestHelper<CANThermistor, manned::ThermistorLogger>(false, std::string("booster_temp"));
    auto msg = CANThermistor();
    msg.temp = 41.5f;
    cooling.rec->on_data(msg);
    booster.rec->on_data(msg);
    cooling.transmitter->assert_has_data({{"cooling_temp", 41.5f}});
    booster.transmitter->assert_has_data({{"booster_temp", 41.5f}});
}

TEST(shore_comms_cpp, sys_util_logger_test) {
    const auto logger = LoggerTestHelper<SysUtilData, SysUtilLogger>(false);
    auto msg = SysUtilData();
    msg.cpu_percent = 23.5f;
    msg.cpu_freq = 1500.0f;
    msg.cpu_temp = 55.25f;
    msg.total_mem = 8000;      // MB; 8000 * 1000000 doesn't fit in an int32
    msg.current_mem = 2500;
    msg.percent_mem = 31.25f;
    msg.disk_total = 64000;
    msg.disk_used = 16000;
    msg.tx_mb = 1.5f;
    msg.rx_mb = 2.5f;
    logger.rec->on_data(msg);
    logger.transmitter->assert_has_data({
        {"rpi.cpu.currentLoad", 23.5f},
        {"rpi.cpu.speed", 1.5f},
        {"rpi.cpu.temp", 55.25f},
        {"rpi.memory.total", 8000000000LL},
        {"rpi.memory.used", 2500000000LL},
        {"rpi.memory.percent", 31.25f},
        {"rpi.disk.total", 64000000000LL},
        {"rpi.disk.used", 16000000000LL},
        {"rpi.net.tx_mb", 1.5f},
        {"rpi.net.rx_mb", 2.5f}
    });
}
