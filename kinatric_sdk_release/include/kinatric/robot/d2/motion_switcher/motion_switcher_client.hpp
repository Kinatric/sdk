#pragma once
#include <kinatric/robot/client/client.hpp>
namespace kinatric::robot::d2 {
class MotionSwitcherClient : public Client {
  public:
    MotionSwitcherClient();
    void Init() override;
     
    int32_t CheckMode(std::string &form, std::string &name);
     
    int32_t SelectMode(const std::string &name = "normal");
     
    int32_t ReleaseMode();
};
}  
