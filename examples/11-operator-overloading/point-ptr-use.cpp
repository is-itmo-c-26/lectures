#include "point-ptr.hpp"
#include <iostream>

int main() {
    const PointPtr pointer{new Point{1, 2}};
    pointer->x = 10;
    std::cout << pointer->x << ' ' << (*pointer).y << '\n';
}
