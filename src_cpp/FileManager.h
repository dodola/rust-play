#pragma once

#include <string>
#include <optional>

class FileManager {
public:
    FileManager();
    ~FileManager();

    std::optional<std::string> ShowOpenDialog();
    std::optional<std::string> ShowSaveDialog();
    
    std::optional<std::string> ReadFile(const std::string& path);
    bool WriteFile(const std::string& path, const std::string& content);

private:
    std::string m_LastDirectory;
};
