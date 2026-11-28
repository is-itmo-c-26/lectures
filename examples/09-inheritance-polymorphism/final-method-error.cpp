#include "logger.hpp"

class ConsoleLogger : public Logger {
public:
    void log() const final {
        std::cout << "ConsoleLogger\n";
    }
};

class ModernLogger : public ConsoleLogger {
public:
    void log() const override {
        std::cout << "ModernLogger\n";
    }
};
