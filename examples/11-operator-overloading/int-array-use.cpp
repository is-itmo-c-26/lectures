#include <iostream>

#include "int-array.hpp"

int main() {
    IntArray values(3);
    values[1] = 42;
    const IntArray& view = values;
    std::cout << view[1] << ' ' << view.Size() << '\n';
}
