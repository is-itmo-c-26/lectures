#include "file-logger.hpp"
#include <iostream>
#include <string>

int main() {
    {
        FileLogger file{"lecture10.log"};
        ILogger& logger = file;
        logger.log("written to file");
    }
    std::ifstream input{"lecture10.log"};
    std::string line;
    std::getline(input, line);
    std::cout << line << '\n';
}
