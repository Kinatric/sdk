// Queries the robot service list. The optional peer address enables directed DDS discovery.
#include <kinatric/robot/d2.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <iostream>
int main(int argc, char **argv) {
    try {
        auto *factory = kinatric::robot::ChannelFactory::Instance();
        factory->Init(argc > 2 ? std::stoi(argv[2]) : 0, argc > 1 ? argv[1] : "",
                      argc > 3 ? argv[3] : "");
        int code;
        {
            kinatric::robot::d2::RobotStateClient state;
            state.Init();
            std::vector<kinatric::robot::d2::ServiceState> list;
            code = state.ServiceList(list);
            for (const auto &s : list)
                std::cout << s.name << " status=" << s.status << " protect=" << s.protect << '\n';
        }
        factory->Release();
        return code ? 1 : 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
