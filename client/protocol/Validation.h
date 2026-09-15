//
// Created by User on 15/09/2026.
//

#ifndef CLIENT_VALIDATION_H
#define CLIENT_VALIDATION_H

#include <string>

constexpr size_t MAX_CLIENT_NAME_LENGTH = 254;

void validate_client_name(const std::string& client_name);

#endif //CLIENT_VALIDATION_H
