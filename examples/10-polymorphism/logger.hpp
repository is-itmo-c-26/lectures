#pragma once
#include <iostream>
#include <string_view>

class Logger {
public:
    virtual void log(std::string_view message) const {
        std::cout << "Logger: " << message << '\n';
    }
    virtual void flush() const {}
    virtual ~Logger() = default;
};
