#pragma once
#include <fstream>
#include <string>

#include "logger.hpp"

class FileLogger : public Logger {
public:
    explicit FileLogger(const std::string& path) : file_(path) {}

    void Log(const std::string& message) override { file_ << message << '\n'; }
    void Flush() override { file_.flush(); }

private:
    std::ofstream file_;  // закрывает файл в своём деструкторе
};
