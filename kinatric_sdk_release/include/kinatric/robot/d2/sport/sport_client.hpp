#pragma once
#include <kinatric/robot/client/client.hpp>
namespace kinatric::robot::d2 {
 
class SportClient : public Client {
  public:
    SportClient();
    void Init() override;
    int32_t Damp();       
    int32_t StopMove();   
    int32_t StandUp();    
    int32_t StandDown();  
     
     
    int32_t Move(float vx, float vy, float vyaw);
};
}  
