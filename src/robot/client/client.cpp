#include <kinatric/robot/client/client.hpp>
#include <kinatric/robot/channel/channel_publisher.hpp>
#include <kinatric/robot/channel/channel_subscriber.hpp>
#include <kinatric/idl/detail/rpc/Request_.hpp>
#include <kinatric/idl/detail/rpc/Response_.hpp>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <mutex>
#include <random>
#include <stdexcept>
#include <unordered_set>
namespace kinatric::robot {
using Request = unitree_api::msg::dds_::Request_;
using Response = unitree_api::msg::dds_::Response_;
namespace {
// Share the request counter across clients and seed it to reduce collisions across processes.
std::atomic<int64_t> next_id{
    static_cast<int64_t>((uint64_t(std::random_device{}()) & 0x3fffffffULL) << 32)};
struct Rpc {
    ChannelPublisher<Request> publisher;
    ChannelSubscriber<Response> subscriber;
    std::mutex serial, mutex;
    std::condition_variable changed;
    int64_t pending = 0;
    bool received = false;
    Response response;
    explicit Rpc(const std::string &service)
        : publisher("rt/api/" + service + "/request"),
          subscriber("rt/api/" + service + "/response") {
        subscriber.InitChannel(
            [this](const void *ptr) {
                const auto &value = *static_cast<const Response *>(ptr);
                std::lock_guard<std::mutex> lock(mutex);
                if (pending && value.header().identity().id() == pending) {
                    response = value;
                    received = true;
                    changed.notify_all();
                }
            },
            64);
        publisher.InitChannel();
    }
    ~Rpc() {
        subscriber.CloseChannel();
    }
    int32_t Send(int32_t api, const std::string &parameter, float timeout, std::string &data) {
        std::lock_guard<std::mutex> one_call(serial);
        Request request;
        request.header().identity().id(++next_id);
        request.header().identity().api_id(api);
        // The robot arbitrates control by DDS participant. These requests carry no lease ID.
        request.header().lease().id(0);
        request.header().policy().priority(0);
        request.header().policy().noreply(false);
        request.parameter(parameter);
        const auto end = std::chrono::steady_clock::now() +
                         std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                             std::chrono::duration<float>(timeout));
        // Register the request before publishing so an immediate response can be matched.
        {
            std::lock_guard<std::mutex> lock(mutex);
            pending = request.header().identity().id();
            received = false;
        }
        if (!publisher.Write(request, static_cast<int64_t>(timeout * 1000000))) {
            std::lock_guard<std::mutex> lock(mutex);
            pending = 0;
            return error::Send;
        }
        std::unique_lock<std::mutex> lock(mutex);
        if (!changed.wait_until(lock, end, [&] { return received; })) {
            pending = 0;
            return error::Timeout;
        }
        pending = 0;
        if (response.header().identity().api_id() != api)
            return error::ApiMismatch;
        const auto code = response.header().status().code();
        if (code == 0)
            data = response.data();
        return code;
    }
};
} // namespace
struct Client::Impl {
    std::string service, version;
    std::atomic<float> timeout{5.0f};
    std::unordered_set<int32_t> apis;
    std::unique_ptr<Rpc> rpc;
    explicit Impl(std::string name) : service(std::move(name)) {}
};
Client::Client(std::string service) : impl_(std::make_unique<Impl>(std::move(service))) {}
Client::~Client() = default;
void Client::InitChannel() {
    if (!impl_->rpc)
        impl_->rpc = std::make_unique<Rpc>(impl_->service);
}
void Client::SetTimeout(float seconds) {
    if (!std::isfinite(seconds) || seconds <= 0 || seconds > 3600)
        throw std::invalid_argument("timeout must be finite and in (0,3600] seconds");
    impl_->timeout = seconds;
}
void Client::SetTimeout(int64_t us) {
    if (us <= 0)
        throw std::invalid_argument("timeout must be positive");
    SetTimeout(static_cast<float>(us) / 1000000.f);
}
void Client::SetApiVersion(std::string version) {
    impl_->version = std::move(version);
}
const std::string &Client::GetApiVersion() const {
    return impl_->version;
}
void Client::RegistApi(int32_t api) {
    impl_->apis.insert(api);
}
int32_t Client::Call(int32_t api, const std::string &p) {
    std::string ignored;
    return Call(api, p, ignored);
}
int32_t Client::Call(int32_t api, const std::string &p, std::string &data) {
    if (!impl_->rpc || (api != 1 && impl_->apis.count(api) == 0))
        return error::ApiNotRegistered;
    return impl_->rpc->Send(api, p, impl_->timeout.load(), data);
}
std::string Client::GetServerApiVersion() {
    std::string version;
    const auto code = Call(1, "{}", version);
    if (code)
        throw std::runtime_error("server version query failed: " + std::to_string(code));
    return version;
}
const char *error::Message(int32_t code) {
    switch (code) {
    case Ok:
        return "accepted";
    case Send:
        return "DDS send failed";
    case ApiNotRegistered:
        return "client is not initialized or API is not registered";
    case Timeout:
        return "response timed out; execution outcome is unknown";
    case ApiMismatch:
        return "response API mismatch";
    case Data:
        return "invalid or stale feedback";
    case NotImplemented:
        return "unsupported by deployment";
    case InvalidParameter:
        return "invalid parameter";
    case ControlOccupied:
        return "control is occupied, locked or denied by the deployment";
    case NotReady:
        return "operation unavailable on the deployment";
    default:
        return "deployment or transport error";
    }
}
} // namespace kinatric::robot
