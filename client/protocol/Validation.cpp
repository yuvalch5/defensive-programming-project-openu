#include "Validation.h"

#include <format>
#include <stdexcept>
#include <cctype>

// validates a client's name
void validate_client_name(const std::string& client_name) {
    if (client_name.empty()) {
        throw std::invalid_argument("Client name cannot be empty");
    }

    // check if name is too long
    if (client_name.size() > MAX_CLIENT_NAME_LENGTH) {
        throw std::invalid_argument(
            std::format("Client name is too long. Max length allowed: {}, got {}", MAX_CLIENT_NAME_LENGTH, client_name.size()));
    }

    // checks if all chars can be printed to the screen (if there are control chars like \n, \0, \t it returns falls)
    for (char character : client_name) {
        if (!std::isprint(static_cast<unsigned char>(character))) {
            throw std::invalid_argument("Client name must contain printable ASCII characters only");
        }
    }
}
