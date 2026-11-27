#pragma once
#include <iostream>
#include <string>

class Logger {
public:
    // По умолчанию сообщение никуда не пишется и сбрасывать нечего
    virtual void Log(const std::string& /*message*/) {}
    virtual void Flush() {}
};

class ConsoleLogger : public Logger {
public:
    void Log(const std::string& message) override {
        std::cout << message << '\n';
    }
};
