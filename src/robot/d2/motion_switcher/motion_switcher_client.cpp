#include <kinatric/robot/d2/motion_switcher/motion_switcher_client.hpp>
#include <nlohmann/json.hpp>

namespace kinatric::robot::d2 {
MotionSwitcherClient::MotionSwitcherClient() : Client("motion_switcher") {}
void MotionSwitcherClient::Init() {
    SetApiVersion("1.0.0.1");
    for (int32_t api : {1001, 1002, 1003})
        RegistApi(api);
    InitChannel();
}
int32_t MotionSwitcherClient::CheckMode(std::string &form, std::string &name) {
    std::string data;
    const auto code = Call(1001, "{}", data);
    if (code)
        return code;
    try {
        const auto value = nlohmann::json::parse(data);
        auto f = value.at("form").get<std::string>();
        auto n = value.at("name").get<std::string>();
        form = std::move(f);
        name = std::move(n);
        return 0;
    } catch (const nlohmann::json::exception &) {
        return error::Data;
    }
}
int32_t MotionSwitcherClient::SelectMode(const std::string &name) {
    if (name != "normal")
        return error::InvalidParameter;
    return Call(1002, nlohmann::json{{"name", name}}.dump());
}
int32_t MotionSwitcherClient::ReleaseMode() {
    return Call(1003, "{}");
}
} // namespace kinatric::robot::d2
