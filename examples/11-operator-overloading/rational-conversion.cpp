#include "rational.hpp"

Rational::operator float() const {
    return static_cast<float>(numerator_) / denominator_;
}
