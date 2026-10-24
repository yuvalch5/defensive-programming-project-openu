#include "FilePath.h"
#include <boost/dll/runtime_symbol_info.hpp>

// builds a path to a client file in the same directory as the exe file
std::filesystem::path get_client_file_path(const std::string& file_name) {
    // get the path of dir in which the exe can be found
    const boost::filesystem::path exe_dir = boost::dll::program_location().parent_path();

    // convert into a std path so regular std fstream functions can be used on it, and append the file name
    // i used wstring instead of string to also allow paths that include hebrew or special unicode chars
    return std::filesystem::path(exe_dir.wstring()) / file_name;
}
