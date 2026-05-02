#ifndef FILERAII_H
#define FILERAII_H

#include <string>
#include <vector>
#include <cstdio>
#include <stdexcept>

class FileRaii
{
public:
    FileRaii(const std::string& filename, const std::string& mode);

    ~FileRaii();

    FileRaii(const FileRaii&) = delete;
    FileRaii& operator=(const FileRaii&) = delete;

    FileRaii(FileRaii&& other) noexcept;
    FileRaii& operator=(FileRaii&& other) noexcept;

    std::vector<std::string> readAllLines();
    void writeAllLines(const std::vector<std::string>& lines);
    bool isOpen() const;

private:
    FILE* m_file;
    std::string m_filename;
};

#endif // FILERAII_H
