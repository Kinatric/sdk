#pragma once
#include <cstdint>
namespace kinatric::robot::d2 {
inline constexpr const char *SPORT_API_VERSION = "1.0.0.1";
inline constexpr int32_t SPORT_API_ID_DAMP = 1001, SPORT_API_ID_STOPMOVE = 1003,
                         SPORT_API_ID_STANDUP = 1004, SPORT_API_ID_STANDDOWN = 1005,
                         SPORT_API_ID_MOVE = 1008;
} // namespace kinatric::robot::d2
