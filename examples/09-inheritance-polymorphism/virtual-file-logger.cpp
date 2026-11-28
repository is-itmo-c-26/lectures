#include "virtual-file-logger.hpp"

int main() {
    FileLogger file{"dispatch.log"};
    const Logger& logger = file;
    logger.log();
    logger.log();

    std::ifstream input{"dispatch.log"};
    std::cout << input.rdbuf();
}
