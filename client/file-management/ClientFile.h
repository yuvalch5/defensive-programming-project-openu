#ifndef CLIENT_CLIENTFILE_H
#define CLIENT_CLIENTFILE_H
#include <string>
#include <vector>
#include <filesystem>

// a class which represents a file which has functionality for the client
// two classes inherit from it: MeInfo - which is dedicated for the me.info file, and PrivKeyFile - which is dedicated for the priv.key file
class ClientFile {
protected:
    std::filesystem::path file_path;

    void write_file(const std::vector<std::string>& file_lines) const;

    std::vector<std::string> read_file() const;

public:
    ClientFile(const std::string& file_path);
    virtual ~ClientFile() = default; // a virtual destructor so deleting a MeInfo or a PrivKeyFile through a ClientFile pointer destroys the real object and not only the base part of it

    bool does_file_exist() const;
};


#endif //CLIENT_CLIENTFILE_H
