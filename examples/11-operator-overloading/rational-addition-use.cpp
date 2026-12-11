#include <iostream>

#include "rational-operators.hpp"

int main() {
    const Rational half{1, 2};
    const Rational third{1, 3};
    Rational sum = half + third;
    std::cout << sum << '\n';
    sum += Rational{1, 6};
    std::cout << sum << '\n';
}
