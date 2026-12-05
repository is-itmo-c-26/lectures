class Logger {
public:
    virtual void log() const {}
};

class ConsoleLogger : public Logger {
public:
    void log() const override final {}
};

class ModernLogger : public ConsoleLogger {
public:
    void log() const override {}  // Ошибка: ConsoleLogger::log — final.
};
