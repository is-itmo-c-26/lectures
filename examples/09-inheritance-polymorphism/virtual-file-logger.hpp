#pragma once
#include "logger.hpp"
#include <fstream>

class FileLogger : public Logger {
public:
    explicit FileLogger(const char* filename) : stream_(filename) {
        stream_.exceptions(std::ios::failbit | std::ios::badbit);
    }
    void log() const override {
        stream_ << "FileLogger\n";
        stream_.flush();
    }

private:
    mutable std::ofstream stream_;
};
