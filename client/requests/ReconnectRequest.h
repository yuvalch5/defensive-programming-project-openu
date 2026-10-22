#ifndef CLIENT_RECONNECT_REQUEST_H
#define CLIENT_RECONNECT_REQUEST_H
#include <cstdint>
#include <string>
#include <vector>
#include "Request.h"

// request 827 - a client that is already registered reconnects and asks for a new AES key
// this class (ReconnectRequest) and the class RegistrationRequest are almost identical and have overlapping methods
// but because they are very small, and still have different meanings and usages, i decided to not make them inherit from a parent class

class ReconnectRequest : public Request{
private:
    std::string name;

protected:
    std::vector<uint8_t> pack_fields() const override;
public:
    ReconnectRequest(const std::string& name);
};


#endif //CLIENT_RECONNECT_REQUEST_H
