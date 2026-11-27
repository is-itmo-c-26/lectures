#include <string>

class Logger {
public:
    virtual ~Logger() = default;
    virtual void Log(const std::string& message) = 0;  // чисто виртуальная
};

int main() {
    Logger logger;  // ошибка: Logger — абстрактный класс
}
