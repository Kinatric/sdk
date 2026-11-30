#pragma once
#include <kinatric/common/version.hpp>
#include <cstdint>
#include <memory>
#include <string>
namespace kinatric::robot {
 
namespace error {
inline constexpr int32_t Ok = 0, Unknown = 3001, Send = 3102, ApiNotRegistered = 3103,
                         Timeout = 3104, ApiMismatch = 3105, Data = 3106, NotImplemented = 3203,
                         InvalidParameter = 3204, ControlOccupied = 3205,
                         AuthorizationDenied = ControlOccupied, NotReady = 4202;
const char *Message(int32_t code);
}  
 
 
class Client {
  public:
    explicit Client(std::string service);
    virtual ~Client();
    Client(const Client &) = delete;
    Client &operator=(const Client &) = delete;
    virtual void Init() = 0;
     
    void SetTimeout(float seconds);
    void SetTimeout(int64_t microseconds);
    const std::string &GetApiVersion() const;
     
    std::string GetServerApiVersion();

  protected:
    void SetApiVersion(std::string version);
    void RegistApi(int32_t api);
    void InitChannel();
     
    int32_t Call(int32_t api, const std::string &parameter);
    int32_t Call(int32_t api, const std::string &parameter, std::string &data);

  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}  
