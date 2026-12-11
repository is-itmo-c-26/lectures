#include "rational-operators.hpp"

Rational& Rational::operator+=(const Rational& other) {
    // a/b + c/d = (a*d + c*b) / (b*d), сокращает конструктор
    const int numerator =
        numerator_ * other.denominator_ + other.numerator_ * denominator_;
    *this = Rational{numerator, denominator_ * other.denominator_};
    return *this;
}

Rational operator+(Rational lhs, const Rational& rhs) {
    lhs += rhs;  // lhs — копия левого операнда
    return lhs;
}
