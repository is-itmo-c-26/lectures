#include "virtual-file-logger.hpp"

int main() {
    FileLogger file{"dispatch.log"};
    const Logger& logger = file;
    logger.log("started");
    logger.log("finished");
    logger.flush();

    std::ifstream input{"dispatch.log"};
    std::cout << input.rdbuf();
}
