#include <iostream>

#include "rational-operators.hpp"

int main() {
    Rational number{1, 2};
    const Rational previous = number++;
    std::cout << previous << ' ' << number << '\n';

    const Rational& current = ++number;
    std::cout << std::boolalpha;
    std::cout << current << ' ' << (&current == &number) << '\n';
}
