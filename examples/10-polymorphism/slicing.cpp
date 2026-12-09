#include "logger.hpp"

struct DetailedLogger : Logger {
    void log(std::string_view message) const override {
        std::cout << "DetailedLogger: " << message << '\n';
    }
};

void report_value(Logger logger) {
    logger.log("ready");
}

void report_reference(const Logger& logger) {
    logger.log("ready");
}

int main() {
    DetailedLogger logger;
    report_value(logger);
    report_reference(logger);
}
