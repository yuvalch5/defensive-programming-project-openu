//
// Created by User on 22/09/2026.
//

#ifndef CLIENT_RECEIVEDMESSAGERESPONSE_H
#define CLIENT_RECEIVEDMESSAGERESPONSE_H
#include <array>
#include <cstdint>
#include <vector>
#include "../protocol/Bytes.h"


// response 1604 - the server confirms receiving request 900 or 902 from the client
class ReceivedMessageResponse {
private:
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;
public:
    ReceivedMessageResponse(const std::vector<uint8_t>& payload);
    std::array<uint8_t, CLIENT_ID_BYTES> get_client_id() const;
};


#endif //CLIENT_RECEIVEDMESSAGERESPONSE_H
