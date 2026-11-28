#include "console-logger.hpp"
#include "file-logger.hpp"

int main() {
    ConsoleLogger console;
    FileLogger file{"borrowed.log"};
    ILogger* loggers[] = {&console, &file};

    for (ILogger* logger : loggers) {
        logger->log("ready");
    }
}
