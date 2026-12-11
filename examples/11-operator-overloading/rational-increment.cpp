#include "rational.hpp"

Rational& Rational::operator++() {
    *this += Rational{1};
    return *this;
}

Rational Rational::operator++(int) {
    const Rational previous = *this;
    ++*this;
    return previous;
}
