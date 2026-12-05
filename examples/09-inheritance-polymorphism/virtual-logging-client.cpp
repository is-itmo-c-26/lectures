#include "virtual-console-logger.hpp"
#include "virtual-file-logger.hpp"
#include "virtual-logging-process.hpp"

int main() {
    ConsoleLogger console;
    FileLogger file{"process.log"};
    process(console);
    process(file);
}
