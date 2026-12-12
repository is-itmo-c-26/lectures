#include "file-descriptor.hpp"
#include <iostream>
#include <stdexcept>

int main() {
    const char* path = "raii-file-demo.txt";
    try {
        {
            FileDescriptor output{path, "w"};
            if (std::fputc('#', static_cast<std::FILE*>(output)) == EOF) {
                return 1;
            }
        }

        FileDescriptor input{path, "r"};
        int first = std::fgetc(static_cast<std::FILE*>(input));
        if (first == EOF) {
            return 1;
        }
        std::cout << static_cast<char>(first) << '\n';
    } catch (const std::runtime_error& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
