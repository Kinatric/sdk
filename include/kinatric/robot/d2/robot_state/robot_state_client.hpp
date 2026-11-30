#pragma once
#include <kinatric/robot/client/client.hpp>
#include <vector>
namespace kinatric::robot::d2 {
struct ServiceState {
    std::string name; // Service name reported by the robot, independent of its model.
    int32_t status = 0;
    int32_t protect = 0;
};
class RobotStateClient : public Client {
  public:
    RobotStateClient();
    void Init() override;
    // Replaces the caller's list only after a successful response has been parsed.
    int32_t ServiceList(std::vector<ServiceState> &services);
};
} // namespace kinatric::robot::d2
