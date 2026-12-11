#include "function-templates.hpp"

int main() {
    // print(maximum(10, 20.2)); // Ошибка: T выводится как int и double.
    print(maximum<double>(10, 20.2));
    print(maximum(10.0, 20.2));
}
