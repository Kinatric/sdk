// Monitors D2 state for ten seconds with an optional DDS discovery peer.
#include <kinatric/robot/d2.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <chrono>
#include <iostream>
#include <thread>
int main(int argc, char **argv) {
    try {
        auto *factory = kinatric::robot::ChannelFactory::Instance();
        factory->Init(argc > 2 ? std::stoi(argv[2]) : 0, argc > 1 ? argv[1] : "",
                      argc > 3 ? argv[3] : "");
        {
            kinatric::robot::d2::StateSubscriber state;
            state.Init();
            std::cout << "Participant: " << factory->GetParticipantGuid() << '\n';
            for (int i = 0; i < 20; ++i) {
                const auto s = state.Read();
                std::cout << "online=" << s.Online() << " authorized=" << s.Authorized()
                          << " model=" << s.description.model << " state=" << s.control.state
                          << " phase=" << s.control.action_phase
                          << " valid_joints=" << s.JointFeedbackValid()
                          << " environment=" << s.validity.environment << '\n';
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }
        factory->Release();
        return 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
