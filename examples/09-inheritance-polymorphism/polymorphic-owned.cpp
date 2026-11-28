#include "console-logger.hpp"
#include "file-logger.hpp"
#include <memory>
#include <vector>

int main() {
    std::vector<std::unique_ptr<ILogger>> loggers;
    loggers.push_back(std::make_unique<ConsoleLogger>());
    loggers.push_back(std::make_unique<FileLogger>("owned.log"));

    for (const auto& logger : loggers) {
        logger->log("ready");
    }
}
