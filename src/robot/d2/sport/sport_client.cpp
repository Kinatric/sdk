#include <kinatric/robot/d2/sport/sport_client.hpp>
#include <kinatric/robot/d2/sport/sport_api.hpp>
#include <nlohmann/json.hpp>
#include <cmath>

namespace kinatric::robot::d2 {
SportClient::SportClient() : Client("sport") {}
void SportClient::Init() {
    SetApiVersion(SPORT_API_VERSION);
    for (int32_t api : {1001, 1003, 1004, 1005, 1008})
        RegistApi(api);
    InitChannel();
}
int32_t SportClient::Damp() {
    return Call(1001, "{}");
}
int32_t SportClient::StopMove() {
    return Call(1003, "{}");
}
int32_t SportClient::StandUp() {
    return Call(1004, "{}");
}
int32_t SportClient::StandDown() {
    return Call(1005, "{}");
}
int32_t SportClient::Move(float vx, float vy, float yaw) {
    if (!std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(yaw))
        return error::InvalidParameter;
    return Call(1008, nlohmann::json{{"x", vx}, {"y", vy}, {"z", yaw}}.dump());
}
} // namespace kinatric::robot::d2
