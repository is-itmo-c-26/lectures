#include "logger.hpp"

class ConsoleLogger : public Logger {
public:
    void log() override {
        std::cout << "ConsoleLogger\n";
    }
};
