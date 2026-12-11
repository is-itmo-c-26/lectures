#pragma once
#include "normalize-rational.hpp"

class Rational {
public:
    explicit Rational(int numerator = 0, int denominator = 1)
        : numerator_(numerator), denominator_(denominator) {
        NormalizeRational(numerator_, denominator_);
    }

    int Numerator() const { return numerator_; }
    int Denominator() const { return denominator_; }

    Rational& operator+=(const Rational& other);
    Rational& operator++();    // ++number
    Rational operator++(int);  // number++
    explicit operator double() const;

private:
    int numerator_;
    int denominator_;
};
