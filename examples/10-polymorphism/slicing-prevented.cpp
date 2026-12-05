#include "noncopyable-logger.hpp"

void report(const Logger& logger) {
    logger.log();
}

int main() {
    DetailedLogger logger;
    report(logger);
}
