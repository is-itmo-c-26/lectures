#include <ostream>

#include "rational-operators.hpp"

std::ostream& operator<<(std::ostream& out, const Rational& number) {
    out << number.Numerator() << '/' << number.Denominator();
    return out;  // для цепочки: std::cout << first << second
}
