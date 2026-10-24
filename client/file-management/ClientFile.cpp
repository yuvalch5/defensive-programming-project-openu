#include "ClientFile.h"
#include "FilePath.h"
#include <filesystem>
#include <fstream>
#include <format>
#include <stdexcept>

ClientFile::ClientFile(const std::string& file_path) : file_path(get_client_file_path(file_path)) {}

// checking if file already exists
bool ClientFile::does_file_exist() const {
    return std::filesystem::exists(file_path);
}

// inserting the file content into the new file
void ClientFile::write_file(const std::vector<std::string> &file_lines) const {
    std::ofstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error(std::format("Could not open '{}'", file_path.string()));
    }

    for (const std::string &line : file_lines) {
        file << line << "\n";
    }

    if (!file) {
        throw std::runtime_error(std::format("Failed to write to '{}'", file_path.string()));
    }
}

// reads the file content and returns it
std::vector<std::string> ClientFile::read_file() const {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error(std::format("Could not open '{}'", file_path.string()));
    }

    std::vector<std::string> file_lines;
    std::string line;

    while (std::getline(file, line)) {
        file_lines.push_back(line);
    }

    if (file_lines.empty()) {
        throw std::runtime_error(std::format("File '{}' is empty", file_path.string()));
    }

    return file_lines;
}
