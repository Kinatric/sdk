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


#ifndef CYCLONEDDS_DOMAIN_WRAP_HPP_
#define CYCLONEDDS_DOMAIN_WRAP_HPP_

#include <map>
#include <dds/dds.h>
#include <dds/core/ref_traits.hpp>

namespace org
{
namespace eclipse
{
namespace cyclonedds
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
\
\
\
\

class DomainWrap
{
public:
    typedef ::dds::core::smart_ptr_traits< DomainWrap >::ref_type ref_type;
    typedef ::std::map<dds_domainid_t, ref_type> map_ref_type;
    typedef map_ref_type::iterator map_ref_iter;

public:
    DomainWrap(dds_domainid_t id, const std::string& config);
    DomainWrap(dds_domainid_t id, const ddsi_config& config);
    ~DomainWrap();

private:
    dds_entity_t ddsc_domain;
};

}}}}  

#endif  
