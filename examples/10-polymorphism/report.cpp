#include "file-logger.hpp"
#include "logger.hpp"

void Report(Logger& logger) {
    logger.Log("report is ready");
    logger.Flush();
}

int main() {
    ConsoleLogger console;
    FileLogger file{"log.txt"};
    Report(console);  // ConsoleLogger::Log, Logger::Flush
    Report(file);     // FileLogger::Log, FileLogger::Flush
}
