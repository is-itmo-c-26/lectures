#include "rectangle.hpp"
#include <iostream>

struct Square : Rectangle {};

void double_width(Rectangle& rectangle) {
    rectangle.set_width(rectangle.width() * 2);
}

int main() {
    Square square;
    double_width(square);
    std::cout << square.width() << ' ' << square.height() << '\n';
}
