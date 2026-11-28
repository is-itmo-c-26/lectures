#include "file-logger.hpp"
#include <iostream>
#include <string>

int main() {
    {
        FileLogger file{"lecture09.log"};
        ILogger& logger = file;
        logger.log("written to file");
    }
    std::ifstream input{"lecture09.log"};
    std::string line;
    std::getline(input, line);
    std::cout << line << '\n';
}
