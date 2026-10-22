#ifndef CLIENT_VALIDATION_H
#define CLIENT_VALIDATION_H

#include <string>

constexpr size_t MAX_CLIENT_NAME_LENGTH = 254; // max length allowed for the name of the client without the null terminator

void validate_client_name(const std::string& client_name);

#endif //CLIENT_VALIDATION_H
