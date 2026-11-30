 
 
 
#pragma once
#include <chrono>  
#include <kinatric/robot/channel/channel_factory.hpp>
#include <stdexcept>  
#include <thread>  
#include <utility>  
namespace kinatric::robot {
 
 
 
template <class MSG> class ChannelPublisher {
     
    struct State {
         
        std::shared_ptr<detail::Domain> domain;
         
        dds::domain::DomainParticipant participant;
         
        dds::pub::Publisher publisher;
         
        dds::topic::Topic<MSG> topic;
         
        dds::pub::DataWriter<MSG> writer;
         
        explicit State(const std::string &name)
             
            : domain(ChannelFactory::Instance()->Domain()),
               
              participant(ChannelFactory::Instance()->CreateParticipant()), publisher(participant),
               
              topic(participant, name),
               
              writer(publisher, topic,
                      
                     publisher.default_datawriter_qos()
                          
                         << dds::core::policy::History::KeepLast(10)
                          
                         << dds::core::policy::Reliability::Reliable(
                                 
                                dds::core::Duration::from_millisecs(100))) {
        }
    };
     
    std::string name_;
     
    std::unique_ptr<State> state_;

  public:
     
    explicit ChannelPublisher(std::string name) : name_(std::move(name)) {
    }
     
    void InitChannel() {
         
        state_ = std::make_unique<State>(name_);
    }
     
     
     
     
     
    bool Write(const MSG &value, int64_t waitMicrosec = 0) {
         
        if (!state_ || waitMicrosec < 0)
             
            return false;
         
        try {
             
            const auto end =
                 
                std::chrono::steady_clock::now() + std::chrono::microseconds(waitMicrosec);
             
            while (waitMicrosec > 0 &&
                    
                   state_->writer.publication_matched_status().current_count() == 0) {
                 
                if (std::chrono::steady_clock::now() >= end)
                     
                    return false;
                 
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
             
            state_->writer.write(value);
             
            return true;
         
        } catch (const dds::core::Exception &) {
             
            return false;
        }
    }
     
    void CloseChannel() {
         
        state_.reset();
    }
     
    const std::string &GetChannelName() const {
         
        return name_;
    }
};
 
template <class MSG> using ChannelPublisherPtr = std::shared_ptr<ChannelPublisher<MSG>>;
}  
