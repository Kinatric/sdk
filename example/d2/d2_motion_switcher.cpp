// Queries the current control mode without requesting a handoff.
#include <kinatric/robot/d2.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <iostream>
int main(int argc, char **argv) {
    try {
        auto *factory = kinatric::robot::ChannelFactory::Instance();
        factory->Init(argc > 2 ? std::stoi(argv[2]) : 0, argc > 1 ? argv[1] : "");
        int code;
        {
            kinatric::robot::d2::MotionSwitcherClient mode;
            mode.Init();
            std::string form, name;
            code = mode.CheckMode(form, name);
            std::cout << "code=" << code << " form=" << form << " name=" << name << '\n';
        }
        factory->Release();
        return code ? 1 : 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
