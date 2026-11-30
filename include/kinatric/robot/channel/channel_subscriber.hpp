// Copyright (c) 2026 Chengdu NavBot Technology Co., Ltd.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <atomic>
#include <chrono>
#include <functional>
#include <iostream>
#include <limits>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <stdexcept>
#include <thread>
#include <utility>
namespace kinatric::robot {
enum class SubscriptionQos { BestEffort, Reliable, Retained };
// Callbacks run on a background thread and receive a borrowed pointer to MSG.
// Copy the sample to keep it after the callback returns. Synchronize shared application state.
template <class MSG> class ChannelSubscriber {
    struct State {
        std::shared_ptr<detail::Domain> domain;
        dds::domain::DomainParticipant participant;
        dds::sub::Subscriber subscriber;
        dds::topic::Topic<MSG> topic;
        dds::sub::DataReader<MSG> reader;
        std::function<void(const void *)> callback;
        std::atomic<bool> stop{false};
        std::atomic<int64_t> last{0};
        State(const std::string &name, int depth, std::function<void(const void *)> cb,
              SubscriptionQos qos)
            : domain(ChannelFactory::Instance()->Domain()),
              participant(ChannelFactory::Instance()->CreateParticipant()), subscriber(participant),
              topic(participant, name),
              reader(subscriber, topic, subscriber.default_datareader_qos()
                  << dds::core::policy::History::KeepLast(depth)
                  << (qos == SubscriptionQos::BestEffort ? dds::core::policy::Reliability::BestEffort()
                                                       : dds::core::policy::Reliability::Reliable())
                  << (qos == SubscriptionQos::Retained ? dds::core::policy::Durability::TransientLocal()
                                                      : dds::core::policy::Durability::Volatile())),
              callback(std::move(cb)) {
        }
    };
    std::string name_;
    std::function<void(const void *)> callback_;
    int64_t depth_ = 1;
    SubscriptionQos qos_ = SubscriptionQos::BestEffort;
    std::shared_ptr<State> state_;
    std::thread thread_;

  public:
    explicit ChannelSubscriber(std::string name) : name_(std::move(name)) {
    }
    ChannelSubscriber(std::string name, std::function<void(const void *)> cb, int64_t queuelen = 0)
        : name_(std::move(name)), callback_(std::move(cb)), depth_(queuelen) {
    }
    ~ChannelSubscriber() {
        CloseChannel();
    }
    ChannelSubscriber(const ChannelSubscriber &) = delete;
    ChannelSubscriber &operator=(const ChannelSubscriber &) = delete;
    // Recreates the reader and starts receiving. The callback is required and a queue length of 0 uses depth 1.
    void InitChannel(std::function<void(const void *)> cb, int64_t queuelen = 0,
                     SubscriptionQos qos = SubscriptionQos::BestEffort) {
        callback_ = std::move(cb);
        depth_ = queuelen;
        qos_ = qos;
        InitChannel();
    }
    void InitChannel() {
        if (!callback_ || depth_ < 0 || depth_ > std::numeric_limits<int>::max())
            throw std::invalid_argument("invalid subscriber callback or queue length");
        CloseChannel();
        state_ = std::make_shared<State>(name_, static_cast<int>(depth_ ? depth_ : 1), callback_, qos_);
        // The worker owns the DDS state until it exits, including when a callback closes the channel.
        thread_ = std::thread([s = state_] {
            try {
                while (!s->stop.load()) {
                    for (const auto &sample : s->reader.take()) {
                        if (s->stop.load())
                            break;
                        // DDS can report instance lifecycle events without a message payload.
                        if (!sample.info().valid())
                            continue;
                        s->last.store(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                          std::chrono::steady_clock::now().time_since_epoch())
                                          .count());
                        s->callback(&sample.data());
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(2));
                }
            } catch (const std::exception &e) {
                std::cerr << "Kinatric subscriber stopped: " << e.what() << '\n';
                s->stop.store(true);
            } catch (...) {
                std::cerr << "Kinatric subscriber callback failed\n";
                s->stop.store(true);
            }
        });
    }
    void CloseChannel() {
        if (state_)
            state_->stop.store(true);
        if (thread_.joinable()) {
            // Closing from a callback must let the worker exit on its own.
            if (thread_.get_id() == std::this_thread::get_id())
                thread_.detach();
            else
                thread_.join();
        }
        state_.reset();
    }
    // Local monotonic time in nanoseconds. Returns 0 before the first valid sample and -1 when closed.
    int64_t GetLastDataAvailableTime() const {
        return state_ ? state_->last.load() : -1;
    }
    const std::string &GetChannelName() const {
        return name_;
    }
};
template <class MSG> using ChannelSubscriberPtr = std::shared_ptr<ChannelSubscriber<MSG>>;
} // namespace kinatric::robot
