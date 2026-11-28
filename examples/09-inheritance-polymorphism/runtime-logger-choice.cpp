#include "console-logger.hpp"
#include "file-logger.hpp"
#include "logging-process.hpp"
#include <string_view>

int main(int argc, char* argv[]) {
    ILogger* logger = nullptr;
    if (argc > 1 && std::string_view(argv[1]) == "file") {
        logger = new FileLogger{"runtime.log"};
    } else {
        logger = new ConsoleLogger;
    }
    process(*logger);
    delete logger;
}
