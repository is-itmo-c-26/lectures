#include <iostream>

#include "rational-operators.hpp"

int main() {
    const Rational half{1, 2};
    const Rational same{2, 4};
    const Rational third{1, 3};
    std::cout << std::boolalpha;
    std::cout << (half == same) << ' ' << (half != third) << '\n';
    std::cout << (third < half) << ' ' << (half >= same) << '\n';
    std::cout << ((half <=> third) > 0) << '\n';
}
