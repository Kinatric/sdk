#pragma once
#include <kinatric/common/version.hpp>
#include <cstdint>
#include <dds/dds.hpp>
#include <memory>
#include <string>
namespace kinatric::robot {
namespace detail {
struct Domain;
}
// Manages the process-wide DDS participant shared by all SDK channels.
class ChannelFactory {
  public:
    static ChannelFactory *Instance();
    // Initializes the local DDS domain. networkInterface accepts an interface name or IPv4 address,
    // and peer is an optional discovery address. A nonempty CYCLONEDDS_URI overrides both settings.
    void Init(int32_t domainId = 0, const std::string &networkInterface = "",
              const std::string &peer = "");
    // Returns the local DDS participant GUID in UUID format for on-board authorization.
    std::string GetParticipantGuid() const;
    // Close all channels before releasing or reconfiguring the domain. Reinitialization creates a new GUID.
    void Release();
    // Channels hold a shared Domain reference to keep the participant alive.
    std::shared_ptr<detail::Domain> Domain() const;
    dds::domain::DomainParticipant CreateParticipant() const;

  private:
    ChannelFactory() = default;
};
} // namespace kinatric::robot
