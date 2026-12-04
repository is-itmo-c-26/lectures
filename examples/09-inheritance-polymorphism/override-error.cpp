#include "logger.hpp"

class ConsoleLogger : public Logger {
public:
    void log(std::string_view message) override {
        std::cout << message << '\n';
    }
};
