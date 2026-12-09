#include "non-virtual-interface.hpp"
#include <iostream>

class ConsoleLogger : public Logger {
    void write(const std::string& text) override {
        std::cout << text << '\n';
    }
};

int main() {
    ConsoleLogger logger;
    logger.log("started");
    logger.log("finished");
}
