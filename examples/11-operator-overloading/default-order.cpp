#include <compare>
#include <iostream>

struct Fraction {
    int numerator;
    int denominator;
    std::strong_ordering operator<=>(const Fraction&) const = default;
};

int main() {
    const Fraction half{1, 2};
    const Fraction third{1, 3};
    std::cout << std::boolalpha << (half < third) << '\n';
}
