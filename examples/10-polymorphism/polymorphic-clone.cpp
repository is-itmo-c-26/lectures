#include "cloneable-rectangle.hpp"
#include <iostream>

int main() {
    Rectangle original{2, 3};
    const Shape& shape = original;
    auto copy = shape.clone();

    original.set_width(10);
    std::cout << original.area() << ' ' << copy->area() << '\n';
    std::cout << std::boolalpha << (&shape != copy.get()) << '\n';
}
