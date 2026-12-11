#include "rational-operators.hpp"

bool operator==(const Rational& lhs, const Rational& rhs) {
    // Дроби сокращены, поэтому достаточно сравнить поля
    return lhs.Numerator() == rhs.Numerator() &&
           lhs.Denominator() == rhs.Denominator();
}
