#include "rational.hpp"

Rational::operator double() const {
    return static_cast<double>(numerator_) / denominator_;
}
