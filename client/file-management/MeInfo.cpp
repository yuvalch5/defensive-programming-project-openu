#include "MeInfo.h"

#include <filesystem>
#include <fstream>
#include <format>
#include <stdexcept>

// create new me.info file
MeInfo::MeInfo(const std::string& file_path, const std::string& client_name, const std::array<uint8_t, CLIENT_ID_BYTES>& client_id, const std::string& private_key)
    : ClientFile(file_path), client_name(client_name), client_id(client_id), private_key(private_key) {}

// read existing me.info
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




