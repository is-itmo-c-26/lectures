#include "function-templates.hpp"

int main() {
    int a = 10;
    int b = 20;
    const int& reference = maximum(a, b);
    b = 30;
    print(reference);

    int value = maximum(10, 20);
    print(value);
}
