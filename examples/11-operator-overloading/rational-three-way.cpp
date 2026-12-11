#include <compare>

#include "rational-operators.hpp"

std::strong_ordering operator<=>(const Rational& lhs, const Rational& rhs) {
    // a/b < c/d, если a*d < c*b: знаменатели положительны.
    // long long — чтобы произведение двух int не переполнилось
    const long long left =
        static_cast<long long>(lhs.Numerator()) * rhs.Denominator();
    const long long right =
        static_cast<long long>(rhs.Numerator()) * lhs.Denominator();
    return left <=> right;
}
