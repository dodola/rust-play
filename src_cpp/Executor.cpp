#include "Executor.h"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <array>
#include <memory>
#include <filesystem>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/wait.h>
#endif

namespace fs = std::filesystem;

Executor::Executor()
    : m_TimeoutSeconds(30)
{
    m_TempDir = fs::temp_directory_path().string();
}

Executor::~Executor() {
}

bool Executor::CheckRustcAvailable() {
#ifdef _WIN32
    return system("rustc --version >nul 2>&1") == 0;
#else
    return system("rustc --version >/dev/null 2>&1") == 0;
#endif
}

std::string Executor::CreateTempFile(const std::string& code) {
    static int counter = 0;
    std::string filename = m_TempDir + "/playground_" + 
                          std::to_string(counter++) + ".rs";
    
    std::ofstream file(filename);
    if (!file) {
        return "";
    }
    
    file << code;
    file.close();
    
    return filename;
}

bool Executor::CompileCode(const std::string& sourceFile, 
                           const std::string& outputFile) {
    std::string command = "rustc \"" + sourceFile + "\" -o \"" + outputFile + "\" 2>&1";
    
    int result = system(command.c_str());
    return result == 0;
}

ExecutionResult Executor::RunExecutable(const std::string& executablePath) {
    ExecutionResult result;
    result.success = false;
    
    auto startTime = std::chrono::high_resolution_clock::now();
    
#ifdef _WIN32
    // Windows implementation
    std::string command = "\"" + executablePath + "\" 2>&1";
    FILE* pipe = _popen(command.c_str(), "r");
#else
    // Unix implementation
    std::string command = "\"" + executablePath + "\" 2>&1";
    FILE* pipe = popen(command.c_str(), "r");
#endif

    if (!pipe) {
        result.stderr = "Failed to execute program";
        return result;
    }

    std::array<char, 128> buffer;
    std::string output;
    
    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        output += buffer.data();
    }

#ifdef _WIN32
    int exitCode = _pclose(pipe);
#else
    int exitCode = pclose(pipe);
    exitCode = WEXITSTATUS(exitCode);
#endif

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);

    result.success = (exitCode == 0);
    
    if (result.success) {
        result.stdout = output;
    } else {
        result.stderr = output;
    }

    return result;
}

void Executor::Cleanup(const std::string& sourceFile, 
                       const std::string& executablePath) {
    try {
        if (fs::exists(sourceFile)) {
            fs::remove(sourceFile);
        }
        if (fs::exists(executablePath)) {
            fs::remove(executablePath);
        }
    } catch (const std::exception& e) {
        std::cerr << "Cleanup error: " << e.what() << std::endl;
    }
}

ExecutionResult Executor::Execute(const std::string& code) {
    ExecutionResult result;
    result.success = false;

    // Check if rustc is available
    if (!CheckRustcAvailable()) {
        result.stderr = "Error: rustc not found. Please install Rust from https://rustup.rs/";
        return result;
    }

    // Create temporary source file
    std::string sourceFile = CreateTempFile(code);
    if (sourceFile.empty()) {
        result.stderr = "Error: Failed to create temporary file";
        return result;
    }

    // Determine output executable path
    std::string executablePath = sourceFile;
#ifdef _WIN32
    executablePath = executablePath.substr(0, executablePath.length() - 3) + ".exe";
#else
    executablePath = executablePath.substr(0, executablePath.length() - 3);
#endif

    // Compile the code
    if (!CompileCode(sourceFile, executablePath)) {
        result.stderr = "Compilation failed";
        Cleanup(sourceFile, executablePath);
        return result;
    }

    // Run the executable
    result = RunExecutable(executablePath);

    // Cleanup
    Cleanup(sourceFile, executablePath);

    return result;
}
