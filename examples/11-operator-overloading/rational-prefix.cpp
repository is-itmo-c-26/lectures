#include "rational.hpp"

Rational& Rational::operator++() {
    return *this += Rational{1};
}
