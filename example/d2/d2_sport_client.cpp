// Queries the API version by default. Motion requires an explicit command and an active robot motion session.
// Usage: program <interface> <domain-id> [version|session|stand-up|stand-down|stop|damp|move] [vx vy yaw]
#include <kinatric/robot/d2.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <iostream>
#include <sstream>

namespace {
using namespace kinatric::robot::d2;
int32_t Request(SportClient &sport, const std::string &action, std::istream &arguments) {
    if (action == "version") {
        std::cout << sport.GetServerApiVersion() << '\n';
        return 0;
    }
    if (action == "stand-up")
        return sport.StandUp();
    if (action == "stand-down")
        return sport.StandDown();
    if (action == "stop")
        return sport.StopMove();
    if (action == "damp")
        return sport.Damp();
    float vx = 0, vy = 0, yaw = 0;
    std::string extra;
    if (action == "move" && arguments >> vx >> vy >> yaw && !(arguments >> extra))
        return sport.Move(vx, vy, yaw);
    return kinatric::robot::error::InvalidParameter;
}

void PrintResult(int32_t code) {
    std::cout << "code=" << code << ' ' << kinatric::robot::error::Message(code) << '\n';
}

void Session(SportClient &sport) {
    StateSubscriber states;
    states.Init();
    std::cout << "Start the local motion session on the board before requesting motion.\n"
                 "Commands: status, version, stand-up, stop, stand-down, damp, quit\n";
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string action;
        if (!(input >> action))
            continue;
        if (action == "quit")
            return;
        if (action == "status") {
            const auto state = states.Read();
            std::cout << "online=" << state.Online() << " authorized=" << state.Authorized()
                      << " can_request_control=" << state.CanRequestControl()
                      << " model=" << state.description.model
                      << " state=" << state.control.state
                      << " phase=" << state.control.action_phase << '\n';
        } else if (action == "move") {
            std::cout << "Continuous velocity control requires an application that refreshes Move.\n";
        } else {
            PrintResult(Request(sport, action, input));
        }
    }
}
} // namespace

int main(int argc, char **argv) {
    try {
        auto *factory = kinatric::robot::ChannelFactory::Instance();
        factory->Init(argc > 2 ? std::stoi(argv[2]) : 0, argc > 1 ? argv[1] : "");
        int32_t code = 0;
        {
            kinatric::robot::d2::SportClient sport;
            sport.Init();
            std::cout << "Participant: " << factory->GetParticipantGuid() << '\n';
            const std::string action = argc > 3 ? argv[3] : "version";
            if (action == "version")
                std::cout << sport.GetServerApiVersion() << '\n';
            else if (action == "session")
                Session(sport);
            else {
                std::cout << "Confirm the local motion session is active, then press Enter.\n";
                if (std::cin.get() == EOF)
                    return 1;
                std::ostringstream arguments;
                for (int i = 4; i < argc; ++i)
                    arguments << argv[i] << ' ';
                std::istringstream input(arguments.str());
                code = Request(sport, action, input);
                PrintResult(code);
            }
        }
        factory->Release();
        return code ? 1 : 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
