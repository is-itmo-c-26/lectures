#pragma once
#include "logger.hpp"

class ConsoleLogger : public Logger {
public:
    void log(std::string_view message) const override {
        std::cout << "console: " << message << '\n';
    }
};
