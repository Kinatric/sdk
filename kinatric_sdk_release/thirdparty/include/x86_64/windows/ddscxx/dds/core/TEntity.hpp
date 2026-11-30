#ifndef OMG_TDDS_CORE_ENTITY_HPP_
#define OMG_TDDS_CORE_ENTITY_HPP_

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


#include <string>

#include <dds/core/Reference.hpp>
#include <dds/core/status/Status.hpp>

namespace dds
{
namespace core
{
template <typename DELEGATE>
class TEntity;
}
}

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

template <typename DELEGATE>
class dds::core::TEntity : public virtual dds::core::Reference<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TEntity, dds::core::Reference, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TEntity)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_EXPLICIT(TEntity)

public:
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
\
\
\
\
\
\

    void enable();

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

    const dds::core::status::StatusMask status_changes();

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

    const dds::core::InstanceHandle instance_handle() const;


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

    void close();

     \
\
\
\
\
\
\

    void retain();
};



#endif  
