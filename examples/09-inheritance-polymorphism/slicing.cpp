#include "logger.hpp"

struct DetailedLogger : Logger {
    void log() const override { std::cout << "DetailedLogger\n"; }
};

void report_value(Logger logger) {
    logger.log();
}

void report_reference(const Logger& logger) {
    logger.log();
}

int main() {
    DetailedLogger logger;
    report_value(logger);
    report_reference(logger);
}
