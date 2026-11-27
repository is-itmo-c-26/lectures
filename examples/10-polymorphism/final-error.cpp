#include <string>

#include "logger.hpp"

class QuietLogger : public Logger {
public:
    void Log(const std::string& /*message*/) final {}
};

class LoudLogger : public QuietLogger {
public:
    void Log(const std::string& /*message*/) override {}  // ошибка
};

class FileLogger final : public Logger {};
class BufferedLogger : public FileLogger {};  // ошибка

int main() {}
