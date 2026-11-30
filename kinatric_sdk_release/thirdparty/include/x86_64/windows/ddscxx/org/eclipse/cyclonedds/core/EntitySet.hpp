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


#ifndef CYCLONEDDS_CORE_ENTITY_SET_HPP_
#define CYCLONEDDS_CORE_ENTITY_SET_HPP_

#include <dds/core/InstanceHandle.hpp>

#include <org/eclipse/cyclonedds/core/EntityDelegate.hpp>
#include <org/eclipse/cyclonedds/core/Mutex.hpp>
#include <org/eclipse/cyclonedds/core/WeakReferenceSet.hpp>

#include <vector>
#include <memory>
#include <set>

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace core
{

class EntitySet
{
public:
    typedef std::vector<org::eclipse::cyclonedds::core::ObjectDelegate::weak_ref_type>::iterator vectorIterator;
    typedef std::vector<org::eclipse::cyclonedds::core::ObjectDelegate::weak_ref_type>           vector;

     \
\
\

    void insert(org::eclipse::cyclonedds::core::EntityDelegate& entity);

     \
\
\

    void erase(org::eclipse::cyclonedds::core::EntityDelegate& entity);

     \
\
\

    bool contains(const dds::core::InstanceHandle& handle);

     \
\

    void all_close();

     \
\

    void all_retain();

     \
\

    void all_enable();

     \
\

    vector copy();

private:
    WeakReferenceSet<ObjectDelegate::weak_ref_type>::wset entities;
    Mutex mutex;
};

}
}
}
}

#endif  
