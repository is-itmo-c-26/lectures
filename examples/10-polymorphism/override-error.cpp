#include <iostream>
#include <string>

#include "logger.hpp"

class LoudLogger : public Logger {
public:
    // Лишний const: это другая функция, она не замещает Logger::Log
    void Log(const std::string& message) const override {
        std::cout << message << "!\n";
    }
};

int main() {}
