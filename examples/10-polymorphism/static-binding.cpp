#include <iostream>

struct Logger {
    void log() const { std::cout << "Logger\n"; }
};

struct ConsoleLogger : Logger {
    void log() const { std::cout << "ConsoleLogger\n"; }
};

void report(const Logger& logger) {
    logger.log();
}

int main() {
    ConsoleLogger logger;
    logger.log();
    report(logger);
}
