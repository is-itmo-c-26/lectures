#pragma once
#include "abstract-logger.hpp"
#include <iostream>

class ConsoleLogger : public ILogger {
public:
    void log(std::string_view message) override {
        std::cout << "console: " << message << '\n';
    }
};
