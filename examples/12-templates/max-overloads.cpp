#include "../11-operator-overloading/rational-comparison.hpp"
#include "../11-operator-overloading/rational-io.hpp"
#include <iostream>

int maximum(int a, int b) {
    return a > b ? a : b;
}

const Rational& maximum(const Rational& a, const Rational& b) {
    return a > b ? a : b;
}

int main() {
    const Rational half{1, 2};
    const Rational third{1, 3};
    std::cout << maximum(10, 20) << '\n';
    std::cout << maximum(half, third) << '\n';
}
