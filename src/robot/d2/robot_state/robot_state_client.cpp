#include <kinatric/robot/d2/robot_state/robot_state_client.hpp>
#include <nlohmann/json.hpp>

namespace kinatric::robot::d2 {
RobotStateClient::RobotStateClient() : Client("robot_state") {}
void RobotStateClient::Init() {
    SetApiVersion("1.0.0.1");
    RegistApi(1003);
    InitChannel();
}
int32_t RobotStateClient::ServiceList(std::vector<ServiceState> &services) {
    std::string data;
    const auto code = Call(1003, "{}", data);
    if (code)
        return code;
    try {
        const auto value = nlohmann::json::parse(data);
        if (!value.is_array())
            return error::Data;
        std::vector<ServiceState> parsed;
        for (const auto &item : value)
            parsed.push_back({item.at("name").get<std::string>(), item.at("status").get<int32_t>(),
                              item.at("protect").get<int32_t>()});
        services = std::move(parsed);
        return 0;
    } catch (const nlohmann::json::exception &) {
        return error::Data;
    }
}
} // namespace kinatric::robot::d2
