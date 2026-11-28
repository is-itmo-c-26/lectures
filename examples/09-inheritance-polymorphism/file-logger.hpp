#pragma once
#include "abstract-logger.hpp"
#include <fstream>

class FileLogger : public ILogger {
public:
    explicit FileLogger(const char* filename) : stream_(filename) {
        stream_.exceptions(std::ios::failbit | std::ios::badbit);
    }
    void log(std::string_view message) override {
        stream_ << message << '\n';
        stream_.flush();
    }

private:
    std::ofstream stream_;
};
