#pragma once
#include "logger.hpp"
#include <fstream>

class FileLogger : public Logger {
public:
    explicit FileLogger(const char* filename) : stream_(filename) {}
    void log(std::string_view message) const override {
        stream_ << message << '\n';
    }
    void flush() const override { stream_.flush(); }

private:
    mutable std::ofstream stream_;
};
