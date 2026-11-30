#pragma once
#include <kinatric/common/version.hpp>
#include <cstdint>
#include <memory>
#include <string>
namespace kinatric::robot {
// Local RPC errors use these codes. The client also passes through server result codes.
namespace error {
inline constexpr int32_t Ok = 0, Unknown = 3001, Send = 3102, ApiNotRegistered = 3103,
                         Timeout = 3104, ApiMismatch = 3105, Data = 3106, NotImplemented = 3203,
                         InvalidParameter = 3204, ControlOccupied = 3205,
                         AuthorizationDenied = ControlOccupied, NotReady = 4202;
const char *Message(int32_t code);
} // namespace error
// Synchronous JSON RPC. Each client serializes its calls and sends each request once.
// Finish pending calls before destroying the client.
class Client {
  public:
    explicit Client(std::string service);
    virtual ~Client();
    Client(const Client &) = delete;
    Client &operator=(const Client &) = delete;
    virtual void Init() = 0;
    // Sets the overall discovery and reply budget. The default is five seconds.
    void SetTimeout(float seconds);
    void SetTimeout(int64_t microseconds);
    const std::string &GetApiVersion() const;
    // Queries the remote API version and throws if the request fails.
    std::string GetServerApiVersion();

  protected:
    void SetApiVersion(std::string version);
    void RegistApi(int32_t api);
    void InitChannel();
    // A zero result indicates server acceptance. Use state feedback to confirm asynchronous actions.
    int32_t Call(int32_t api, const std::string &parameter);
    // Updates data only when the server returns success.
    int32_t Call(int32_t api, const std::string &parameter, std::string &data);

  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace kinatric::robot
