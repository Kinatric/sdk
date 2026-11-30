#pragma once
#include <kinatric/robot/client/client.hpp>
namespace kinatric::robot::d2 {
// High-level motion requests. Construction and Init only set up the client.
class SportClient : public Client {
  public:
    SportClient();
    void Init() override;
    int32_t Damp();
    int32_t StopMove(); // Clears the velocity target and requests the robot's deceleration routine.
    // A zero result acknowledges the request. Check for Stand or Passive to confirm completion.
    int32_t StandUp();
    int32_t StandDown();
    // Sends one velocity request and waits for the robot's reply. Linear velocity is in m/s and yaw rate is in rad/s.
    // The caller maintains the stream. The robot revokes authorization if updates lapse for 300 ms.
    int32_t Move(float vx, float vy, float vyaw);
};
} // namespace kinatric::robot::d2
