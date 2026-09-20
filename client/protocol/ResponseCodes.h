#ifndef CLIENT_RESPONSECODES_H
#define CLIENT_RESPONSECODES_H
#include <cstdint>

// All the response codes available in the project
namespace RESPONSE_CODES {
    constexpr uint16_t REGISTRATION_SUCCESS = 1600;
    constexpr uint16_t REGISTRATION_FAIL = 1601;
    constexpr uint16_t AES_KEY_SENT = 1602;
    constexpr uint16_t FILE_RECEIVED = 1603;
    constexpr uint16_t MESSAGE_RECEIVED = 1604;
    constexpr uint16_t GENERAL_ERROR = 1607;
    constexpr uint16_t RECONNECT_SUCCESS = 1605;
    constexpr uint16_t RECONNECT_FAIL = 1606;
}

#endif //CLIENT_RESPONSECODES_H
