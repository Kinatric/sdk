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


#ifndef CYCLONEDDS_CORE_POLICY_TPOLICY_HPP_
#define CYCLONEDDS_CORE_POLICY_TPOLICY_HPP_

#include <org/eclipse/cyclonedds/core/policy/ProprietaryPolicyKind.hpp>

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace core
{
namespace policy
{


 \

template <typename D>
class TShare : public dds::core::Value<D>
{
public:
     \
\

    TShare() { }

     \
\
\
\
\

    TShare(const std::string& name, bool enable) : dds::core::Value<D>(name, enable) { }

     \
\
\
\

    TShare(const TShare& other) : dds::core::Value<D>(other.delegate()) { }

public:
     \
\
\
\

    TShare& name(const std::string& name)
    {
        this->delegate().name(name);
        return *this;
    }

     \
\
\
\

    std::string name() const
    {
        return this->delegate().name();
    }

     \
\
\
\

    TShare& enable(bool enable)
    {
        this->delegate().enable(enable);
        return *this;
    }

     \
\
\
\

    bool enable() const
    {
        return this->delegate().enable();
    }
};




template <typename D>
class TProductData : public dds::core::Value<D>
{
public:
     \
\

    TProductData() { }

     \
\
\
\

    TProductData(const std::string& name) : dds::core::Value<D>(name) { }

     \
\
\
\

    TProductData(const TProductData& other) : dds::core::Value<D>(other.delegate()) { }

public:
     \
\
\
\

    TProductData& name(const std::string& name)
    {
        this->delegate().name(name);
        return *this;
    }

     \
\
\
\

    std::string name() const
    {
        return this->delegate().name();
    }
};


template <typename D>
class TSubscriptionKey : public dds::core::Value<D>
{
public:
     \
\

    TSubscriptionKey() { }

     \
\
\
\
\

    explicit TSubscriptionKey(bool use_key_list, const std::string& key) :
        dds::core::Value<D>(use_key_list, key) { }

     \
\
\
\
\

    explicit TSubscriptionKey(bool use_key_list, const dds::core::StringSeq& keys) :
        dds::core::Value<D>(use_key_list, keys) { }


     \
\
\
\

    TSubscriptionKey(const TSubscriptionKey& other) :
        dds::core::Value<D>(other.delegate()) { }

public:
     \
\
\
\

    TSubscriptionKey& key(const std::string& key)
    {
        this->delegate().key(key);
        return *this;
    }

     \
\
\
\

    TSubscriptionKey& key(const dds::core::StringSeq& keys)
    {
        this->delegate().key(keys);
        return *this;
    }

     \
\
\
\

    const dds::core::StringSeq key() const
    {
        return this->delegate().key();
    }

     \
\
\
\

    TSubscriptionKey& use_key_list(bool use_key_list)
    {
        this->delegate().use_key_list(use_key_list);
        return *this;
    }

     \
\
\
\

    bool use_key_list() const
    {
        return this->delegate().use_key_list();
    }
};

template <typename D>
class TReaderLifespan : public dds::core::Value<D>
{
public:
     \
\

    TReaderLifespan() { }

     \
\
\
\
\

    explicit TReaderLifespan(bool used, const dds::core::Duration& duration) :
        dds::core::Value<D>(used, duration) { }

     \
\
\
\

    TReaderLifespan(const TReaderLifespan& other) :
        dds::core::Value<D>(other.delegate()) { }


public:
     \
\
\
\

      TReaderLifespan& used(bool used)
      {
          this->delegate().used(used);
          return *this;
      }

       \
\
\
\

      bool used() const
      {
          return this->delegate().used();
      }

     \
\
\
\

    TReaderLifespan& duration(const dds::core::Duration& duration)
    {
        this->delegate().duration(duration);
        return *this;
    }

     \
\
\
\

    const dds::core::Duration duration() const
    {
        return this->delegate().duration();
    }
};




 \
\

template <typename D>
class TScheduling : public dds::core::Value<D>
{
public:
     \
\

    TScheduling() { }

     \
\
\
\
\
\

    TScheduling(const org::eclipse::cyclonedds::core::policy::SchedulingKind::Type& scheduling_kind,
                const org::eclipse::cyclonedds::core::policy::SchedulingPriorityKind::Type& scheduling_priority_kind,
                int32_t scheduling_priority)
        : dds::core::Value<D>(scheduling_kind, scheduling_priority_kind, scheduling_priority)
    {
    }

     \
\
\
\

    TScheduling(const TScheduling& other)
        : dds::core::Value<D>(other.delegate())
    {
    }

public:
     \
\
\
\

    TScheduling& scheduling_kind(const org::eclipse::cyclonedds::core::policy::SchedulingKind::Type& scheduling_kind)
    {
        this->delegate().scheduling_kind(scheduling_kind);
        return *this;
    }

     \
\
\
\

    org::eclipse::cyclonedds::core::policy::SchedulingKind::Type scheduling_kind() const
    {
        return this->delegate().scheduling_kind();
    }

     \
\
\
\

    TScheduling& scheduling_kind(const org::eclipse::cyclonedds::core::policy::SchedulingPriorityKind::Type& scheduling_priority_kind)
    {
        this->delegate().scheduling_priority_kind(scheduling_priority_kind);
        return *this;
    }

     \
\
\
\

    org::eclipse::cyclonedds::core::policy::SchedulingPriorityKind::Type scheduling_priority_kind() const
    {
        return this->delegate().scheduling_priority_kind();
    }

     \
\
\
\

    TScheduling& scheduling_priority(int32_t scheduling_priority)
    {
        this->delegate().scheduling_priority(scheduling_priority);
        return *this;
    }

     \
\
\
\

    int32_t scheduling_priority() const
    {
        return this->delegate().scheduling_priority();
    }
};


 \
\

template <typename D>
class TListenerScheduling : public org::eclipse::cyclonedds::core::policy::TScheduling<D>
{
public:
     \
\

    TListenerScheduling() { }
    explicit TListenerScheduling(const org::eclipse::cyclonedds::core::policy::SchedulingKind::Type& scheduling_kind,
                                 const org::eclipse::cyclonedds::core::policy::SchedulingPriorityKind::Type& scheduling_priority_kind,
                                 int32_t scheduling_priority)
        : org::eclipse::cyclonedds::core::policy::TScheduling<D>(scheduling_kind, scheduling_priority_kind, scheduling_priority)
    {
    }
};


 \
\

template <typename D>
class TWatchdogScheduling : public org::eclipse::cyclonedds::core::policy::TScheduling<D>
{
public:
     \
\

    TWatchdogScheduling() { }
    explicit TWatchdogScheduling(const org::eclipse::cyclonedds::core::policy::SchedulingKind::Type& scheduling_kind,
                                 const org::eclipse::cyclonedds::core::policy::SchedulingPriorityKind::Type& scheduling_priority_kind,
                                 int32_t scheduling_priority)
        : org::eclipse::cyclonedds::core::policy::TScheduling<D>(scheduling_kind, scheduling_priority_kind, scheduling_priority)
    {
    }
};


}
}
}
}
}

#endif  
