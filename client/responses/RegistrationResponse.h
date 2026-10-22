#ifndef CLIENT_REGISTRATIONRESPONSE_H
#define CLIENT_REGISTRATIONRESPONSE_H
#include <array>
#include <cstdint>
#include <vector>
#include "../protocol/Bytes.h"


// response 1600 - registration succeeded and the server sends the new client id
class RegistrationResponse {
private:
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;

public:
    RegistrationResponse(const std::vector<uint8_t>& payload);

    std::array<uint8_t, CLIENT_ID_BYTES> get_client_id() const;
};

#endif //CLIENT_REGISTRATIONRESPONSE_H
