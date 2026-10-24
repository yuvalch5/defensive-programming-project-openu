#include "PrivKeyFile.h"

#include <format>
#include <stdexcept>

PrivKeyFile::PrivKeyFile(const std::string& file_path) : ClientFile(file_path) {}

// saves the private key to the file
void PrivKeyFile::save_private_key_file(const std::string& private_key) const {
    write_file({private_key});
}

// reads the private key from the file and checks that it contains exactly one line
std::string PrivKeyFile::load_private_key_file() const {
    const std::vector<std::string> file_lines = read_file();

    if (file_lines.size() != 1) {
        throw std::runtime_error(std::format("'{}' must contain exactly one line", file_path.string()));
    }

    return file_lines[0];
}