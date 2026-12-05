#include "noncopyable-logger.hpp"

void report(Logger logger) {
    logger.log();
}

int main() {
    DetailedLogger logger;
    report(logger);
}
