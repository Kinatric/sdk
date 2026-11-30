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
 
 
class ChannelFactory {
  public:
    static ChannelFactory *Instance();
     
     
    void Init(int32_t domainId = 0, const std::string &networkInterface = "",
              const std::string &peer = "");
     
    std::string GetParticipantGuid() const;
     
    void Release();
     
    std::shared_ptr<detail::Domain> Domain() const;
    dds::domain::DomainParticipant CreateParticipant() const;

  private:
    ChannelFactory() = default;
};
}  
