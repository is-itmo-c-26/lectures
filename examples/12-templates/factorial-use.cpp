#include "factorial.hpp"
#include <iostream>

int main() {
    static_assert(Factorial<5>::value == 120);
    std::cout << Factorial<5>::value << '\n';
}
