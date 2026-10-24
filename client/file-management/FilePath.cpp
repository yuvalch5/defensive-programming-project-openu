#include "FilePath.h"

// makes boost::dll use std::filesystem instead of boost::filesystem
// this way no casting is needed for using fstream functions
#define BOOST_DLL_USE_STD_FS
#include <boost/dll/runtime_symbol_info.hpp>

// builds a path to a client file in the same directory as the exe file
std::filesystem::path get_client_file_path(const std::string& file_name) {
    // get the path of dir in which the exe can be found
    const std::filesystem::path exe_dir = boost::dll::program_location().parent_path();

    // append the file name to the exe's directory path
    return exe_dir / file_name;
}
