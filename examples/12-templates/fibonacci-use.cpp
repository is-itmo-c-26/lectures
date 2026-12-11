#include "fibonacci.hpp"
#include <iostream>

int main() {
    static_assert(Fibonacci<10>::value == 55);
    std::cout << Fibonacci<10>::value << '\n';
}
