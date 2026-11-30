#include <kinatric/robot/d2w.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <chrono>
#include <iostream>
#include <thread>

int main(int argc, char **argv) {
    using namespace kinatric::robot;
    if (argc < 3 || argc > 4) {
        std::cerr << "Usage: kinatric_d2w_low_level <local-interface> <domain> [peer]\n";
        return 2;
    }
    try {
        auto *factory = ChannelFactory::Instance();
        factory->Init(std::stoi(argv[2]), argv[1], argc == 4 ? argv[3] : "");
        int32_t code = error::Data;
        {
            d2w::StateSubscriber reader;
            reader.Init();
            const std::array<float, d2w::LegJointCount> gains{};
            d2w::LowCmd frame;
            for (unsigned i = 0; i < 100; ++i) {
                code = d2w::LowLevelClient::MakeHoldCommand(reader.Read(), gains, gains, frame);
                if (code == 0) {
                    std::cout << "Constructed a local D2W frame, CRC=" << frame.crc()
                              << "; wheels neutral; no command sent\n";
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        }
        factory->Release();
        if (code)
            std::cerr << "No fresh D2W joint feedback.\n";
        return code ? 1 : 0;
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
