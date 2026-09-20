#include "Transfer.h"
#include "../protocol/Validation.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/json_parser.hpp>

#include <format>
#include <stdexcept>

constexpr uint32_t MIN_PORT_NUMBER = 1;
constexpr uint32_t MAX_PORT_NUMBER = 65535;

Transfer::Transfer(const std::string& path_to_file) {
    boost::property_tree::ptree boost_tree;
    boost::property_tree::read_json(path_to_file, boost_tree);

    client_name = boost_tree.get<std::string>("server.client");
    validate_client_name(client_name);

    server_ip = boost_tree.get<std::string>("server.ip");
    if (server_ip.empty()) {
        throw std::invalid_argument("Sever ip cannot be empty");
    }

    file_path = boost_tree.get<std::string>("server.file_path");
    if (file_path.empty()) {
        throw std::invalid_argument("File path cannot be empty");
    }

    // max port can contain 16 bits max, but to allow exception handling for larger values, the port reading in handled at 32 bits
    const uint32_t port_number = boost_tree.get<uint32_t>("server.port");
    if (port_number < MIN_PORT_NUMBER || port_number > MAX_PORT_NUMBER) {
        throw std::invalid_argument(std::format("Port number must be between {} and {}, got {}", MIN_PORT_NUMBER, MAX_PORT_NUMBER, port_number));
    }
    // after validating the port number, cast it to 16 bits
    server_port = static_cast<uint16_t>(port_number);
}

std::string Transfer::get_server_ip() const {
    return server_ip;
}

uint16_t Transfer::get_server_port() const {
    return server_port;
}

std::string Transfer::get_client_name() const {
    return client_name;
}

std::string Transfer::get_file_path() const {
    return file_path;
}


