#include <iostream>

#include "rational.hpp"

int main() {
    const Rational third{1, 3};
    const double value = static_cast<double>(third);
    std::cout << value << '\n';
}
