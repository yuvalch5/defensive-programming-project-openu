#ifndef CLIENT_CLIENTFILE_H
#define CLIENT_CLIENTFILE_H
#include <string>
#include <vector>

class ClientFile {
protected:
    std::string file_path;

    void write_file(const std::vector<std::string>& file_lines) const;

    std::vector<std::string> read_file() const;

public:
    ClientFile(const std::string& file_path);
    virtual ~ClientFile() = default;

    bool does_file_exist() const;
};


#endif //CLIENT_CLIENTFILE_H
