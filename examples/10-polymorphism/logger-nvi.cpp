#include <iostream>
#include <string>

class Logger {
public:
    virtual ~Logger() = default;

    // Общий формат для всех наследников
    void Log(const std::string& message) { Write("[log] " + message); }

private:
    virtual void Write(const std::string& text) = 0;
};

class ConsoleLogger : public Logger {
private:
    void Write(const std::string& text) override { std::cout << text << '\n'; }
};

int main() {
    ConsoleLogger logger;
    logger.Log("start");
    logger.Log("stop");
}
