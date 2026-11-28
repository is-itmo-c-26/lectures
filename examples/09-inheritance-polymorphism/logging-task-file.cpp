#include <fstream>
#include <string_view>

class FileLogger {
public:
    explicit FileLogger(const char* filename) : stream_(filename) {
        stream_.exceptions(std::ios::failbit | std::ios::badbit);
    }
    void log(std::string_view message) {
        stream_ << message << '\n';
    }
private:
    std::ofstream stream_;
};

void process(FileLogger& logger) {
    logger.log("started");
    logger.log("finished");
}

int main() {
    FileLogger logger{"task.log"};
    process(logger);
}
