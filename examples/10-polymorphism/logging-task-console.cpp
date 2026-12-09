#include <iostream>
#include <string_view>

class ConsoleLogger {
public:
    void log(std::string_view message) {
        std::cout << message << '\n';
    }
};

void process(ConsoleLogger& logger) {
    logger.log("started");
    logger.log("finished");
}

int main() {
    ConsoleLogger logger;
    process(logger);
}
