#include "console-logger.hpp"
#include "file-logger.hpp"
#include <vector>

int main() {
    std::vector<ILogger*> loggers;
    loggers.push_back(new ConsoleLogger);
    loggers.push_back(new FileLogger{"manual.log"});

    for (ILogger* logger : loggers) {
        logger->log("ready");
    }
    for (ILogger* logger : loggers) {
        delete logger;
    }
}
