#include <iostream>
#include <sstream>

#include "rational-operators.hpp"

int main() {
    std::istringstream input{"2/4 3/0"};
    Rational number{7, 8};
    if (input >> number) {
        std::cout << number << '\n';
    }
    if (!(input >> number)) {
        std::cout << "invalid input, number = " << number << '\n';
    }
}
