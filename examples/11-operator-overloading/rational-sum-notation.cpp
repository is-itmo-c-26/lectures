#include "add-rationals.hpp"
#include "rational-addition.hpp"
#include "rational-io.hpp"
#include <iostream>

int main() {
    const Rational a{1, 2}, b{1, 3}, c{1, 6};

    const Rational by_function = add_rationals(add_rationals(a, b), c);
    const Rational by_operator = a + b + c;

    std::cout << by_function << ' ' << by_operator << '\n';
}
