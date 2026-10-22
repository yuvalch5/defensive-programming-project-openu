#ifndef CLIENT_REGISTRATION_REQUEST_H
#define CLIENT_REGISTRATION_REQUEST_H
#include <cstdint>
#include <string>
#include <vector>
#include "Request.h"


// request 825 - represents a registration request sent by the client
class RegistrationRequest : public Request{
private:
    std::string name;

protected:
    std::vector<uint8_t> pack_fields() const override;
public:
    RegistrationRequest(const std::string& name);
};


#endif //CLIENT_REGISTRATION_REQUEST_H
