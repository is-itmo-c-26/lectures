#include "console-logger.hpp"

int main() {
    ConsoleLogger console;
    ILogger& logger = console;
    logger.log("concrete implementation");
}
