// Builds a hold frame from validated feedback without publishing motor commands.
// Usage: program <interface> <domain-id> <kp> <kd>
#include <kinatric/robot/d2.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <chrono>
#include <iostream>
#include <thread>
int main(int argc, char **argv) {
    try {
        if (argc != 5)
            throw std::invalid_argument(
                "arguments: local-interface domain kp kd; this example never sends commands");
        auto *factory = kinatric::robot::ChannelFactory::Instance();
        factory->Init(std::stoi(argv[2]), argv[1]);
        int code = kinatric::robot::error::Data;
        {
            kinatric::robot::d2::StateSubscriber states;
            states.Init();
            std::array<float, 12> kp, kd;
            kp.fill(std::stof(argv[3]));
            kd.fill(std::stof(argv[4]));
            for (int i = 0; i < 100; ++i) {
                kinatric::d2::msg::dds_::LowCmd_ command;
                code = kinatric::robot::d2::LowLevelClient::MakeHoldCommand(states.Read(), kp, kd,
                                                                            command);
                if (!code) {
                    std::cout << "constructed measured hold command, CRC=" << command.crc()
                              << "; no command sent\n";
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        }
        factory->Release();
        return code ? 1 : 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
