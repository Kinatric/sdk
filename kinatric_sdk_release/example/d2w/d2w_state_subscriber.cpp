#include <kinatric/robot/d2w.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <chrono>
#include <iostream>
#include <thread>

int main(int argc, char **argv) {
    using namespace kinatric::robot;
    try {
        auto *factory = ChannelFactory::Instance();
        factory->Init(argc > 2 ? std::stoi(argv[2]) : 0, argc > 1 ? argv[1] : "",
                      argc > 3 ? argv[3] : "");
        bool matched = false;
        {
            d2w::StateSubscriber reader;
            reader.Init();
            for (unsigned i = 0; i < 20; ++i) {
                const auto state = reader.Read();
                std::cout << "online=" << state.Online() << " model=" << state.description.model
                          << " actuators=" << state.description.joint_count
                          << " state=" << state.control.state;
                if (state.description.Matches(d2w::RobotModel::D2W)) {
                    matched |= state.Online();
                    if (state.JointFeedbackValid()) {
                        std::cout << " wheel_rad_s=";
                        for (size_t slot = d2w::LegJointCount; slot < d2w::ActuatorCount; ++slot)
                            std::cout << ' ' << state.low_state.motor_state()[slot].dq();
                    }
                }
                std::cout << '\n';
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }
        factory->Release();
        return matched ? 0 : 1;
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
