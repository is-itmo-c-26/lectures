#include "../11-operator-overloading/rational-comparison.hpp"
#include "../11-operator-overloading/rational-io.hpp"
#include "function-templates.hpp"

int main() {
    const Rational half{1, 2};
    const Rational third{1, 3};
    print(maximum(half, third));
}
