#include "Transfer.h"
#include "../file-management/FilePath.h"
#include "../protocol/Validation.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/json_parser.hpp>

#include <format>
#include <stdexcept>
#include <fstream>

constexpr uint32_t MIN_PORT_NUMBER = 1;
constexpr uint32_t MAX_PORT_NUMBER = 65535;

Transfer::Transfer(const std::string& path_to_file) {
    boost::property_tree::ptree boost_tree;
    std::ifstream file(get_client_file_path(path_to_file)); // open transfer.json from the exe's directory

    if (!file.is_open()) {
        throw std::runtime_error("Could not open transfer.json");
    }

    boost::property_tree::read_json(file, boost_tree); // read the transfer.json file

    client_name = boost_tree.get<std::string>("server.client");
    validate_client_name(client_name);

    server_ip = boost_tree.get<std::string>("server.ip");
    if (server_ip.empty()) {
        throw std::invalid_argument("Sever ip cannot be empty");
    }

    // read the entries in "files" list in the transfer.json file one by one
    for (const std::pair<const std::string, boost::property_tree::ptree>& file_node : boost_tree.get_child("files")) {
        const std::string current_file_path = file_node.second.get_value<std::string>(); // extract the file path (file_node.first is the name field of the node, which is empty because entries in an array don't have a name)

        // the current file path cannot be empty, it has to actually contain a file path
        if (current_file_path.empty()) {
            throw std::invalid_argument("File path cannot be empty");
        }

        //add the current file path to the list
        file_paths.push_back(current_file_path);
    }

    // the file_paths list must not be empty, it has to contain at least one file path
    if (file_paths.empty()) {
        throw std::invalid_argument("The files list cannot be empty");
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

std::vector<std::string> Transfer::get_file_paths() const {
    return file_paths;
}