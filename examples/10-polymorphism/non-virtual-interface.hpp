#pragma once
#include <string>

class Logger {
public:
    void log(const std::string& message) {
        write("[log] " + message);
    }
    virtual ~Logger() = default;

private:
    virtual void write(const std::string& text) = 0;
};
