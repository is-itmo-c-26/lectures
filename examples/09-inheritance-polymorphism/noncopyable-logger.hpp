#pragma once
#include <iostream>

class Logger {
public:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;
    virtual ~Logger() = default;
    virtual void log() const { std::cout << "Logger\n"; }
};

struct DetailedLogger : Logger {
    void log() const override { std::cout << "DetailedLogger\n"; }
};
