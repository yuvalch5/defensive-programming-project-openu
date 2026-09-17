#include "MeInfo.h"

#include <filesystem>
#include <fstream>
#include <format>
#include <stdexcept>

MeInfo::MeInfo(const std::string& client_name, const std::array<uint8_t, CLIENT_ID_BYTES>& client_id, const std::string& private_key) : client_name(client_name), client_id(client_id), private_key(private_key) {}

const std::array<uint8_t, CLIENT_ID_BYTES> &MeInfo::get_client_id() const {
    return client_id;
}

const std::string &MeInfo::get_client_name() const {
    return client_name;
}

// checking if me.info already exists
bool MeInfo::does_me_info_exist(const std::string &me_info_path) {
    return std::filesystem::exists(me_info_path);
}

// creating me.info after a client registers to the server
void MeInfo::save_me_info(const std::string &me_info_path) const {
    std::ofstream me_info_file(me_info_path);

    if (!me_info_file.is_open()) {
        throw std::runtime_error(std::format("Could not open '{}'", me_info_path));
    }

    const std::vector<uint8_t> client_id_bytes(client_id.begin(), client_id.end());

    // writing into 'me.info'
    me_info_file << client_name << "\n";
    me_info_file << bytes::convert_bytes_to_hex(client_id_bytes) << "\n";
    me_info_file << private_key << "\n";

    // if writing to me.info fails
    if (!me_info_file) {
        throw std::runtime_error(std::format("Failed to write to '{}'", me_info_path));
    }
}




