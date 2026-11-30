#pragma once
#include <kinatric/robot/client/client.hpp>
namespace kinatric::robot::d2 {
class MotionSwitcherClient : public Client {
  public:
    MotionSwitcherClient();
    void Init() override;
    // A mode name of "normal" means high-level control owns the robot. An empty name confirms release.
    int32_t CheckMode(std::string &form, std::string &name);
    // The current robot service supports "normal". Keep low-level streaming active until handoff is confirmed.
    int32_t SelectMode(const std::string &name = "normal");
    // Requests release of high-level control. Confirm the empty mode with CheckMode before taking over.
    int32_t ReleaseMode();
};
} // namespace kinatric::robot::d2
