#pragma once
#include <kinatric/idl/d2/LowCmd_.hpp>
#include <kinatric/robot/d2/state/state_subscriber.hpp>
namespace kinatric::robot::d2 {
 
uint32_t CalculateCrc(const kinatric::d2::msg::dds_::LowCmd_ &command);
uint32_t CalculateCrc(const kinatric::d2::msg::dds_::LowState_ &state);
bool VerifyCrc(const kinatric::d2::msg::dds_::LowState_ &state);
class LowLevelClient {
  public:
    LowLevelClient();
    explicit LowLevelClient(RobotModel model);
    ~LowLevelClient();
    LowLevelClient(const LowLevelClient &) = delete;
    LowLevelClient &operator=(const LowLevelClient &) = delete;
    void Init();
     
    static kinatric::d2::msg::dds_::LowCmd_ MakeNeutralCommand();
     
     
    static int32_t MakeHoldCommand(const StateSnapshot &measured,
                                   const std::array<float, JointCount> &kp,
                                   const std::array<float, JointCount> &kd,
                                   kinatric::d2::msg::dds_::LowCmd_ &output);
     
    static int32_t MakeHoldCommand(RobotModel model, const StateSnapshot &measured,
                                   const std::array<float, JointCount> &kp,
                                   const std::array<float, JointCount> &kd,
                                   kinatric::d2::msg::dds_::LowCmd_ &output);
     
     
     
    int32_t Write(const kinatric::d2::msg::dds_::LowCmd_ &command, int64_t discovery_wait_us = 0);

  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}  
