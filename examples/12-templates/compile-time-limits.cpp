#include "factorial.hpp"
#include "fibonacci.hpp"
#include <iostream>

int main() {
    std::cout << Factorial<20>::value << '\n';
    std::cout << Fibonacci<93>::value << '\n';
    // (void)Factorial<21>::value; // Ошибка: 21! не помещается в uint64_t.
    // (void)Fibonacci<94>::value; // Ошибка: F(94) не помещается в uint64_t.
}
