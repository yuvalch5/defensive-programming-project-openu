#ifndef CLIENT_REGISTRATIONRESPONSE_H
#define CLIENT_REGISTRATIONRESPONSE_H
#include <array>
#include <cstdint>
#include <vector>


class RegistrationResponse {
private:
    std::array<uint8_t, 16> client_id;

public:
    RegistrationResponse(const std::vector<uint8_t>& payload);

    std::array<uint8_t, 16> get_client_id() const;
};

#endif //CLIENT_REGISTRATIONRESPONSE_H
