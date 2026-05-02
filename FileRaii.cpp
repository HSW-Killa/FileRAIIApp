#include "FileRaii.h"
#include <iostream>

FileRaii::FileRaii(const std::string& filename, const std::string& mode)
    : m_file(nullptr)
    , m_filename(filename)
{
    m_file = fopen(filename.c_str(), mode.c_str());
    if (!m_file) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }
}

FileRaii::~FileRaii()
{
    if (m_file) {
        fclose(m_file);
        m_file = nullptr;
    }
}

FileRaii::FileRaii(FileRaii&& other) noexcept
    : m_file(other.m_file)
    , m_filename(std::move(other.m_filename))
{
    other.m_file = nullptr;
}

FileRaii& FileRaii::operator=(FileRaii&& other) noexcept
{
    if (this != &other) {
        if (m_file) {
            fclose(m_file);
        }
        m_file = other.m_file;
        m_filename = std::move(other.m_filename);
        other.m_file = nullptr;
    }
    return *this;
}

bool FileRaii::isOpen() const
{
    return m_file != nullptr;
}

std::vector<std::string> FileRaii::readAllLines()
{
    std::vector<std::string> lines;

    if (!m_file) {
        return lines;
    }

    rewind(m_file);

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), m_file)) {
        std::string line = buffer;
        if (!line.empty() && line.back() == '\n') {
            line.pop_back();
        }
        lines.push_back(line);
    }

    return lines;
}

void FileRaii::writeAllLines(const std::vector<std::string>& lines)
{
    if (!m_file) {
        throw std::runtime_error("Файл не открыт для записи");
    }

    freopen(m_filename.c_str(), "w", m_file);

    for (const auto& line : lines) {
        fprintf(m_file, "%s\n", line.c_str());
    }

    fflush(m_file);
}
