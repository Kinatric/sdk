#pragma once
#include <kinatric/robot/client/client.hpp>
#include <vector>
namespace kinatric::robot::d2 {
struct ServiceState {
    std::string name;     
    int32_t status = 0;   
    int32_t protect = 0;  
};
class RobotStateClient : public Client {
  public:
    RobotStateClient();
    void Init() override;
     
    int32_t ServiceList(std::vector<ServiceState> &services);
};
}  
