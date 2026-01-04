#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

// For simple file dialogs, we'll use a basic implementation
// In a real application, you'd want to use a proper file dialog library
// like nativefiledialog or platform-specific APIs

FileManager::FileManager()
    : m_LastDirectory(".")
{
}

FileManager::~FileManager() {
}

std::optional<std::string> FileManager::ShowOpenDialog() {
    // Simple console-based file selection
    // In a real application, use a proper file dialog
    std::cout << "Enter file path to open (or press Enter to cancel): ";
    std::string path;
    std::getline(std::cin, path);
    
    if (path.empty()) {
        return std::nullopt;
    }
    
    return path;
}

std::optional<std::string> FileManager::ShowSaveDialog() {
    // Simple console-based file selection
    // In a real application, use a proper file dialog
    std::cout << "Enter file path to save (or press Enter to cancel): ";
    std::string path;
    std::getline(std::cin, path);
    
    if (path.empty()) {
        return std::nullopt;
    }
    
    return path;
}

std::optional<std::string> FileManager::ReadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        return std::nullopt;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

bool FileManager::WriteFile(const std::string& path, const std::string& content) {
    std::ofstream file(path);
    if (!file) {
        return false;
    }

    file << content;
    return file.good();
}
