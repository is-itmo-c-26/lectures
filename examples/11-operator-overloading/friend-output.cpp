#include <iostream>

#include "normalize-rational.hpp"

class Rational {
public:
    explicit Rational(int numerator = 0, int denominator = 1)
        : numerator_(numerator), denominator_(denominator) {
        NormalizeRational(numerator_, denominator_);
    }

    friend std::ostream& operator<<(std::ostream& out, const Rational& number) {
        out << number.numerator_ << '/' << number.denominator_;
        return out;
    }

private:
    int numerator_;
    int denominator_;
};

int main() {
    const Rational half{2, 4};
    std::cout << half << '\n';
}
