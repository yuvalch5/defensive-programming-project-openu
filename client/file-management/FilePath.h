#ifndef CLIENT_FILEPATH_H
#define CLIENT_FILEPATH_H

#include <filesystem>
#include <string>

std::filesystem::path get_client_file_path(const std::string& file_name);

#endif //CLIENT_FILEPATH_H

