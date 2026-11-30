#ifndef OMG_DDS_SUB_TDATA_READER_HPP_
#define OMG_DDS_SUB_TDATA_READER_HPP_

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

#include <dds/core/detail/conformance.hpp>
#include <dds/sub/AnyDataReader.hpp>
#include <dds/topic/ContentFilteredTopic.hpp>
#include <dds/topic/TopicInstance.hpp>
#include <dds/sub/LoanedSamples.hpp>
#include <dds/sub/Subscriber.hpp>


namespace dds
{
namespace sub
{
template <typename T, template <typename Q> class DELEGATE>
class DataReader;

template <typename T>
class DataReaderListener;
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

template <typename T, template <typename Q> class DELEGATE>
class dds::sub::DataReader : public dds::sub::TAnyDataReader< DELEGATE<T> >
{

public:
     \
\

    typedef ::dds::sub::DataReaderListener<T> Listener;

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

    class Selector
    {
    public:
         \
\
\
\

        Selector(DataReader& dr);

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

        Selector& instance(const dds::core::InstanceHandle& handle);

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

        Selector& next_instance(const dds::core::InstanceHandle& handle);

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

        Selector& state(const dds::sub::status::DataState& state);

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

        Selector& content(const dds::sub::Query& query);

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

        Selector& max_samples(uint32_t maxsamples);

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

        dds::sub::LoanedSamples<T> read();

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

        dds::sub::LoanedSamples<T> take();

         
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

        template <typename SamplesFWIterator>
        uint32_t
        read(SamplesFWIterator sfit, uint32_t max_samples);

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

        template <typename SamplesFWIterator>
        uint32_t
        take(SamplesFWIterator sfit,  uint32_t max_samples);

         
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

        template <typename SamplesBIIterator>
        uint32_t
        read(SamplesBIIterator sbit);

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

        template <typename SamplesBIIterator>
        uint32_t
        take(SamplesBIIterator sbit);

    private:
        typename DELEGATE<T>::Selector impl_;
    };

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
\

    class ManipulatorSelector
    {
    public:
         \
\
\
\
\
\
\

        ManipulatorSelector(DataReader& dr);

         \
\
\
\
\
\
\
\

        bool read_mode();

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

        void read_mode(bool readmode);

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

        ManipulatorSelector& max_samples(uint32_t n);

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

        ManipulatorSelector& instance(const dds::core::InstanceHandle& handle);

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

        ManipulatorSelector& next_instance(const dds::core::InstanceHandle& handle);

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

        ManipulatorSelector& state(const dds::sub::status::DataState& state);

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

        ManipulatorSelector& content(const dds::sub::Query& query);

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

        ManipulatorSelector&
        operator >>(dds::sub::LoanedSamples<T>& samples);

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

        ManipulatorSelector&
        operator >> (ManipulatorSelector & (manipulator)(ManipulatorSelector&));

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

        template <typename Functor>
        ManipulatorSelector
        operator >> (Functor f);

    private:
        typename DELEGATE<T>::ManipulatorSelector impl_;

    };

public:
    OMG_DDS_REF_TYPE_PROTECTED_DC_T(DataReader, dds::sub::TAnyDataReader, T, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(DataReader)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_DEFAULT(DataReader)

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

    DataReader(const dds::sub::Subscriber& sub,
               const ::dds::topic::Topic<T>& topic);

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

    DataReader(const dds::sub::Subscriber& sub,
               const ::dds::topic::Topic<T>& topic,
               const dds::sub::qos::DataReaderQos& qos,
               dds::sub::DataReaderListener<T>* listener = NULL,
               const dds::core::status::StatusMask& mask = ::dds::core::status::StatusMask::none());

    #ifdef OMG_DDS_CONTENT_SUBSCRIPTION_SUPPORT

     
    DataReader(const dds::sub::Subscriber& sub,
               const ::dds::topic::ContentFilteredTopic<T>& topic);

     
    DataReader(const dds::sub::Subscriber& sub,
               const ::dds::topic::ContentFilteredTopic<T>& topic,
               const dds::sub::qos::DataReaderQos& qos,
               dds::sub::DataReaderListener<T>* listener = NULL,
               const dds::core::status::StatusMask& mask = ::dds::core::status::StatusMask::none());
    #endif  

    #ifdef OMG_DDS_MULTI_TOPIC_SUPPORT

     
    DataReader(const dds::sub::Subscriber& sub,
               const ::dds::topic::MultiTopic<T>& topic);

     
    DataReader(const dds::sub::Subscriber& sub,
               const ::dds::topic::MultiTopic<T>& topic,
               const dds::sub::qos::DataReaderQos& qos,
               dds::sub::DataReaderListener<T>* listener = NULL,
               const dds::core::status::StatusMask& mask = ::dds::core::status::StatusMask::none());

    #endif  

public:
     

     \
\
\
\
\
\
\

     dds::sub::status::DataState default_filter_state();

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

    DataReader& default_filter_state(const dds::sub::status::DataState& state);

     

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

    DataReader& operator>>(dds::sub::LoanedSamples<T>& ls);

     
    ManipulatorSelector
    operator>> (ManipulatorSelector & (manipulator)(ManipulatorSelector&));

     
    template <typename Functor>
    ManipulatorSelector
    operator>> (Functor f);


     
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

    LoanedSamples<T> read();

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
\
\
\
\
\

    LoanedSamples<T> take();

     

     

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

    template <typename SamplesFWIterator>
    uint32_t
    read(SamplesFWIterator sfit,
         uint32_t max_samples);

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

    template <typename SamplesFWIterator>
    uint32_t
    take(SamplesFWIterator sfit,
         uint32_t max_samples);


     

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

    template <typename SamplesBIIterator>
    uint32_t
    read(SamplesBIIterator sbit);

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

    template <typename SamplesBIIterator>
    uint32_t
    take(SamplesBIIterator sbit);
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

    Selector select();

     
     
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

    dds::topic::TopicInstance<T> key_value(const dds::core::InstanceHandle& h);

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

    T& key_value(T& sample, const dds::core::InstanceHandle& h);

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

    const dds::core::InstanceHandle
    lookup_instance(const T& key) const;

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

    void listener(Listener* listener,
                  const dds::core::status::StatusMask& event_mask);

     \
\
\
\
\
\
\
\

    Listener* listener() const;
};


#endif  
