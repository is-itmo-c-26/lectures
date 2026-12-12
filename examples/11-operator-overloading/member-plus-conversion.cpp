#include "rational-io.hpp"
#include <iostream>

struct Fraction {
    Rational value;

    Fraction(int numerator, int denominator = 1) : value{numerator, denominator} {}

    Fraction operator+(const Fraction& rhs) const {
        Fraction sum = *this;
        sum.value += rhs.value;
        return sum;
    }
};

int main() {
    const Fraction half{1, 2};
    // Fraction other = 1 + half;  // Ошибка. У int нет метода operator+.
    Fraction sum = half + 1;       // half.operator+(Fraction{1})
    std::cout << sum.value << '\n';
}
