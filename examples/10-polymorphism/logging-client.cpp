#include "console-logger.hpp"
#include "file-logger.hpp"
#include "logging-process.hpp"

int main() {
    ConsoleLogger console;
    process(console);

    FileLogger file{"process.log"};
    process(file);
}
