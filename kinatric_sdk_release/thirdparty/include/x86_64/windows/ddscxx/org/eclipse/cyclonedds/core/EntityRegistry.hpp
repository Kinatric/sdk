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


#ifndef CYCLONEDDS_CORE_ENTITY_REGISTRY_HPP_
#define CYCLONEDDS_CORE_ENTITY_REGISTRY_HPP_

#include <dds/core/detail/WeakReferenceImpl.hpp>
#include <org/eclipse/cyclonedds/core/Mutex.hpp>

#include <map>

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace core
{

template <typename T, typename U>
class EntityRegistry
{
public:
     \
\
\
\

    void insert(T key, U& val)
    {
        mutex.lock();
        registry[key] = dds::core::WeakReference<U>(val);
        mutex.unlock();
    }

     \
\
\

    void remove(T key)
    {
        mutex.lock();
        registry.erase(key);
        mutex.unlock();
    }

     \
\
\
\
\

    U get(T key)
    {
        typename std::map<T, dds::core::WeakReference<U> >::iterator it;

        mutex.lock();
        it = registry.find(key);

        U entity(dds::core::null);
        if(it != registry.end())
        {
            entity = it->second.lock();
        }
        mutex.unlock();

        return entity;
    }

private:
    std::map<T, dds::core::WeakReference<U> > registry;
    org::eclipse::cyclonedds::core::Mutex mutex;
};

}
}
}
}

#endif  
