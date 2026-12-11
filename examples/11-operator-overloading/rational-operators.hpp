#pragma once
#include <compare>
#include <iosfwd>

#include "rational.hpp"

Rational operator+(Rational lhs, const Rational& rhs);
bool operator==(const Rational& lhs, const Rational& rhs);
std::strong_ordering operator<=>(const Rational& lhs, const Rational& rhs);
std::ostream& operator<<(std::ostream& out, const Rational& number);
std::istream& operator>>(std::istream& in, Rational& number);
