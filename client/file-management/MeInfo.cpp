#include "MeInfo.h"

#include <filesystem>
#include <format>
#include <stdexcept>
#include <algorithm>

// preparing the object for createing a new me.info file
MeInfo::MeInfo(const std::string& file_path, const std::string& client_name, const std::array<uint8_t, CLIENT_ID_BYTES>& client_id, const std::string& private_key)
    : ClientFile(file_path), client_name(client_name), client_id(client_id), private_key(private_key) {}

// preparing the object for reading an existing me.info
MeInfo::MeInfo(const std::string& file_path) : ClientFile(file_path), client_id{} {}

const std::array<uint8_t, CLIENT_ID_BYTES> &MeInfo::get_client_id() const {
    return client_id;
}

const std::string &MeInfo::get_client_name() const {
    return client_name;
}

// creating me.info after a client registers to the server
void MeInfo::save_me_info() const {
    const std::vector<uint8_t> client_id_bytes(client_id.begin(), client_id.end());

    write_file({client_name, bytes::convert_bytes_to_hex(client_id_bytes), private_key});
}

// reads an existing me.info and fills the identity fields from it
void MeInfo::load_me_info() {
    const std::vector<std::string> file_lines = read_file();

    if (file_lines.size() != ME_INFO_LINES) {
        throw std::runtime_error(std::format("'{}' must contain {} lines, got {}", file_path.string(), ME_INFO_LINES, file_lines.size()));
    }

    // convert the client id from hexadecimal text in the file back to bytes
    const std::vector<uint8_t> client_id_bytes = bytes::convert_hex_to_bytes(file_lines[CLIENT_ID_INDEX]);

    if (client_id_bytes.size() != CLIENT_ID_BYTES) {
        throw std::runtime_error(std::format("Client id in '{}' must be {} bytes long, got {}", file_path.string(), CLIENT_ID_BYTES, client_id_bytes.size()));
    }

    // Insert the identity fields to the class's fields
    client_name = file_lines[CLIENT_NAME_INDEX];
    std::copy(client_id_bytes.begin(), client_id_bytes.end(), client_id.begin());
    private_key = file_lines[PRIVATE_KEY_INDEX];
}




