#ifndef OMG_DDS_DOMAIN_DISCOVERY_HPP_
#define OMG_DDS_DOMAIN_DISCOVERY_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\



#include <dds/core/InstanceHandle.hpp>
#include <dds/domain/DomainParticipant.hpp>


namespace dds
{
namespace domain
{

 \
\
\
\
\
\
\
\
\
\
\
\
\

void OMG_DDS_API ignore(const dds::domain::DomainParticipant& dp, const dds::core::InstanceHandle& handle);

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\

template <typename FwdIterator>
void ignore(const dds::domain::DomainParticipant& dp, FwdIterator begin, FwdIterator end);


}
}
#endif  
