#include <istream>

#include "rational-operators.hpp"

std::istream& operator>>(std::istream& in, Rational& number) {
    int numerator = 0;
    int denominator = 0;
    char separator = '\0';
    if (in >> numerator >> separator >> denominator) {
        if (separator == '/' && denominator != 0) {
            number = Rational{numerator, denominator};
        } else {
            in.setstate(std::ios::failbit);  // формат неверный
        }
    }
    return in;
}
