#ifndef CLIENT_REGISTRATION_REQUEST_H
#define CLIENT_REGISTRATION_REQUEST_H
#include <cstdint>
#include <string>
#include <vector>


class RegistrationRequest {
private:
    std::string name;
public:
    RegistrationRequest(const std::string& name);

    std::vector<uint8_t> pack_payload() const;
};


#endif //CLIENT_REGISTRATION_REQUEST_H
