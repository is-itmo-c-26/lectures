#include "function-templates.hpp"
#include <string>

int main() {
    std::string first = "def";
    std::string second = "abc";
    print(maximum(first, second));

    // print(maximum("def", "abc")); // Сравниваются адреса.
    print(maximum<std::string>("def", "abc"));
    // const auto& ref = maximum<std::string>("def", "abc"); // Висячая ссылка.
}
