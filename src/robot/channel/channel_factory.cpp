#include <kinatric/robot/channel/channel_factory.hpp>
#include <dds/dds.h>
#include <cstdlib>
#include <iomanip>
#include <mutex>
#include <sstream>
#include <stdexcept>
namespace kinatric::robot {
namespace detail {
struct Domain {
    dds_entity_t handle;
    int id;
    dds::domain::DomainParticipant participant{dds::core::null};
    Domain(int domain, const std::string &xml)
        : handle(dds_create_domain(domain, xml.c_str())), id(domain) {
        if (handle < 0)
            throw std::runtime_error(std::string("DDS domain: ") + dds_strretcode(handle));
        try {
            participant = dds::domain::DomainParticipant(id);
        } catch (...) {
            dds_delete(handle);
            throw;
        }
    }
    ~Domain() {
        // Close the participant before deleting the underlying C DDS domain.
        if (participant != dds::core::null)
            participant.close();
        dds_delete(handle);
    }
};
} // namespace detail
namespace {
// Serialize checks and updates to the shared DDS environment.
std::mutex environment_mutex;
std::shared_ptr<detail::Domain> active;
std::string selected_interface, selected_peer;
std::string Escape(const std::string &text) {
    std::string out;
    for (char c : text)
        switch (c) {
        case '&':
            out += "&amp;";
            break;
        case '<':
            out += "&lt;";
            break;
        case '>':
            out += "&gt;";
            break;
        case '"':
            out += "&quot;";
            break;
        case '\'':
            out += "&apos;";
            break;
        default:
            out += c;
        }
    return out;
}
} // namespace
ChannelFactory *ChannelFactory::Instance() {
    static ChannelFactory factory;
    return &factory;
}
void ChannelFactory::Init(int32_t id, const std::string &nic, const std::string &peer) {
    if (id < 0 || id > 232)
        throw std::invalid_argument("domain ID must be 0..232");
    std::lock_guard<std::mutex> lock(environment_mutex);
    if (active) {
        if (active->id == id && selected_interface == nic && selected_peer == peer)
            return;
        throw std::logic_error("close all channels and Release before changing DDS settings");
    }
    std::string xml = "<CycloneDDS><Domain Id=\"" + std::to_string(id) + "\"><General>";
    if (!nic.empty()) {
        const bool address = nic.find_first_not_of("0123456789.") == std::string::npos;
        xml += "<Interfaces><NetworkInterface " + std::string(address ? "address" : "name") +
               "=\"" + Escape(nic) + "\"/></Interfaces>";
    }
    if (!peer.empty())
        xml += "<AllowMulticast>false</AllowMulticast>";
    xml += "</General><Discovery><ParticipantIndex>auto</ParticipantIndex>";
    if (!peer.empty())
        xml += "<Peers><Peer Address=\"" + Escape(peer) + "\"/></Peers>";
    xml += "</Discovery></Domain></CycloneDDS>";
    if (const char *external = std::getenv("CYCLONEDDS_URI"); external && *external)
        xml = external;
    active = std::make_shared<detail::Domain>(id, xml);
    selected_interface = nic;
    selected_peer = peer;
}
std::shared_ptr<detail::Domain> ChannelFactory::Domain() const {
    std::lock_guard<std::mutex> lock(environment_mutex);
    if (!active)
        throw std::logic_error("call ChannelFactory::Init first");
    return active;
}
dds::domain::DomainParticipant ChannelFactory::CreateParticipant() const {
    return Domain()->participant;
}
std::string ChannelFactory::GetParticipantGuid() const {
    auto domain = Domain();
    dds_guid_t guid{};
    if (dds_get_guid(domain->participant.delegate()->get_ddsc_entity(), &guid) < 0)
        throw std::runtime_error("cannot obtain participant GUID");
    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (size_t i = 0; i < 16; ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10)
            out << '-';
        out << std::setw(2) << unsigned(guid.v[i]);
    }
    return out.str();
}
void ChannelFactory::Release() {
    std::lock_guard<std::mutex> lock(environment_mutex);
    if (active && active.use_count() != 1)
        throw std::logic_error("DDS channels are still alive");
    active.reset();
    selected_interface.clear();
    selected_peer.clear();
}
} // namespace kinatric::robot
