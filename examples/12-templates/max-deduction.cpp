#include "function-templates.hpp"

int main() {
    int a = 10;
    int b = 20;
    print<int>(maximum<int>(a, b));
    print(maximum(a, b));
    print(maximum<double>(a, b));
}
