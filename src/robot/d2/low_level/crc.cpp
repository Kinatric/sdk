#include <kinatric/robot/d2/low_level/low_level_client.hpp>
#include "kinatric_wire.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
namespace kinatric::robot::d2 {
namespace {
// Use the IDL-generated C layout for the CRC and zero-initialize its padding.
static_assert(sizeof(unitree_go_msg_dds__LowCmd_) == 812, "unexpected command CRC layout");
static_assert(offsetof(unitree_go_msg_dds__LowCmd_, crc) == 808, "unexpected command CRC offset");
template <class T> uint32_t Crc(const T &raw) {
    const auto *b = reinterpret_cast<const unsigned char *>(&raw);
    uint32_t crc = 0xffffffffU;
    for (size_t i = 0; i < offsetof(T, crc); i += 4) {
        const uint32_t word = uint32_t(b[i]) | (uint32_t(b[i + 1]) << 8) |
                              (uint32_t(b[i + 2]) << 16) | (uint32_t(b[i + 3]) << 24);
        crc ^= word;
        for (int bit = 0; bit < 32; ++bit)
            crc = (crc & 0x80000000U) ? (crc << 1) ^ 0x04c11db7U : crc << 1;
    }
    return crc;
}
template <class A, class B> void Copy(const A &from, B &to) {
    std::copy(from.begin(), from.end(), std::begin(to));
}
} // namespace
uint32_t CalculateCrc(const kinatric::d2::msg::dds_::LowCmd_ &m) {
    unitree_go_msg_dds__LowCmd_ r;
    std::memset(&r, 0, sizeof(r));
    Copy(m.head(), r.head);
    r.level_flag = m.level_flag();
    r.frame_reserve = m.frame_reserve();
    Copy(m.sn(), r.sn);
    Copy(m.version(), r.version);
    r.bandwidth = m.bandwidth();
    for (size_t i = 0; i < 20; ++i) {
        const auto &a = m.motor_cmd()[i];
        auto &b = r.motor_cmd[i];
        b.mode = a.mode();
        b.q = a.q();
        b.dq = a.dq();
        b.tau = a.tau();
        b.kp = a.kp();
        b.kd = a.kd();
        Copy(a.reserve(), b.reserve);
    }
    r.bms_cmd.off = m.bms_cmd().off();
    Copy(m.bms_cmd().reserve(), r.bms_cmd.reserve);
    Copy(m.wireless_remote(), r.wireless_remote);
    Copy(m.led(), r.led);
    Copy(m.fan(), r.fan);
    r.gpio = m.gpio();
    r.reserve = m.reserve();
    return Crc(r);
}
uint32_t CalculateCrc(const kinatric::d2::msg::dds_::LowState_ &m) {
    unitree_go_msg_dds__LowState_ r;
    std::memset(&r, 0, sizeof(r));
    Copy(m.head(), r.head);
    r.level_flag = m.level_flag();
    r.frame_reserve = m.frame_reserve();
    Copy(m.sn(), r.sn);
    Copy(m.version(), r.version);
    r.bandwidth = m.bandwidth();
    const auto &imu = m.imu_state();
    Copy(imu.quaternion(), r.imu_state.quaternion);
    Copy(imu.gyroscope(), r.imu_state.gyroscope);
    Copy(imu.accelerometer(), r.imu_state.accelerometer);
    Copy(imu.rpy(), r.imu_state.rpy);
    r.imu_state.temperature = imu.temperature();
    for (size_t i = 0; i < 20; ++i) {
        const auto &a = m.motor_state()[i];
        auto &b = r.motor_state[i];
        b.mode = a.mode();
        b.q = a.q();
        b.dq = a.dq();
        b.ddq = a.ddq();
        b.tau_est = a.tau_est();
        b.q_raw = a.q_raw();
        b.dq_raw = a.dq_raw();
        b.ddq_raw = a.ddq_raw();
        b.temperature = a.temperature();
        b.lost = a.lost();
        Copy(a.reserve(), b.reserve);
    }
    const auto &a = m.bms_state();
    auto &b = r.bms_state;
    b.version_high = a.version_high();
    b.version_low = a.version_low();
    b.status = a.status();
    b.soc = a.soc();
    b.current = a.current();
    b.cycle = a.cycle();
    Copy(a.bq_ntc(), b.bq_ntc);
    Copy(a.mcu_ntc(), b.mcu_ntc);
    Copy(a.cell_vol(), b.cell_vol);
    Copy(m.foot_force(), r.foot_force);
    Copy(m.foot_force_est(), r.foot_force_est);
    r.tick = m.tick();
    Copy(m.wireless_remote(), r.wireless_remote);
    r.bit_flag = m.bit_flag();
    r.adc_reel = m.adc_reel();
    r.temperature_ntc1 = m.temperature_ntc1();
    r.temperature_ntc2 = m.temperature_ntc2();
    r.power_v = m.power_v();
    r.power_a = m.power_a();
    Copy(m.fan_frequency(), r.fan_frequency);
    r.reserve = m.reserve();
    return Crc(r);
}
bool VerifyCrc(const kinatric::d2::msg::dds_::LowState_ &state) {
    return state.crc() == CalculateCrc(state);
}
} // namespace kinatric::robot::d2
