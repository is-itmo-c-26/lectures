#include <iostream>
#include <random>

#include "named-shapes.hpp"

int main() {
    const Circle circle;
    const Square square;
    const Shape* shape = &circle;

    std::random_device random;  // источник случайных чисел
    if (random() % 2 == 0) {
        shape = &square;
    }
    std::cout << shape->Name() << '\n';  // circle или square?
}
