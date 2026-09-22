//
// Created by User on 22/09/2026.
//

#ifndef CLIENT_CRCREQUEST_H
#define CLIENT_CRCREQUEST_H
#include <cstdint>
#include <string>
#include <vector>

#include "Request.h"

// all three requests have the same structure
constexpr uint16_t CRC_VALID_CODE = 900;
constexpr uint16_t CRC_INVALID_AND_RESEND_CODE = 901;
constexpr uint16_t CRC_INVALID_GIVE_UP_CODE = 902;


class CrcRequest : public Request {
private:
    std::string file_name;

protected:
    std::vector<uint8_t> pack_fields() const override;
public:
    CrcRequest(const std::string& file_name, uint16_t code);
};


#endif //CLIENT_CRCREQUEST_H
