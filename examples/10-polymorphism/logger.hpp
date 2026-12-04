#pragma once
#include <iostream>
#include <string>

class Logger {
public:
    // По умолчанию сообщение никуда не пишется и сбрасывать нечего
    virtual void Log(const std::string& /*message*/) {}
    virtual void Flush() {}
    virtual ~Logger() = default;  // зачем он нужен — в конце лекции
};

class ConsoleLogger : public Logger {
public:
    void Log(const std::string& message) override {
        std::cout << message << '\n';
    }
};
