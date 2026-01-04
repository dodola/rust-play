#pragma once

#include <string>
#include <chrono>

struct ExecutionResult {
    std::string stdout;
    std::string stderr;
    bool success;
    std::chrono::milliseconds executionTime;
};

class Executor {
public:
    Executor();
    ~Executor();

    ExecutionResult Execute(const std::string& code);
    bool CheckRustcAvailable();

private:
    std::string CreateTempFile(const std::string& code);
    bool CompileCode(const std::string& sourceFile, const std::string& outputFile);
    ExecutionResult RunExecutable(const std::string& executablePath);
    void Cleanup(const std::string& sourceFile, const std::string& executablePath);

private:
    std::string m_TempDir;
    int m_TimeoutSeconds;
};
