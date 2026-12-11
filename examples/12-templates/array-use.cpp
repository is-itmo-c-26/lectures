#include "array.hpp"
#include <iostream>

int main() {
    Array<int, 3> values;
    values[0] = 10;
    const Array<int, 3>& view = values;
    std::cout << view[0] << ' ' << view[1] << '\n';
    std::cout << values.size() << '\n';
}
