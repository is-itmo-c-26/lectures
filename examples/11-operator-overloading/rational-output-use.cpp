#include <iostream>

#include "rational-operators.hpp"

int main() {
    const Rational first{1, 2};
    Rational second;
    Rational third;
    third = second = first;
    std::cout << first << ' ' << second << ' ' << third << '\n';
}
