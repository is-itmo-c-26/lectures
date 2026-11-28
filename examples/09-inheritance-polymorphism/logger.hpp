#pragma once
#include <iostream>

class Logger {
public:
    virtual void log() const {
        std::cout << "Logger\n";
    }
    virtual ~Logger() = default;
};
