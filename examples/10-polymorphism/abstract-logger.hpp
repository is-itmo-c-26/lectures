#pragma once
#include <string_view>

class ILogger {
public:
    virtual void log(std::string_view message) = 0;
    virtual ~ILogger() = default;
};
