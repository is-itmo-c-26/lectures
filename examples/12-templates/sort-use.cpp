#include "bubble-sort.hpp"
#include <iostream>

int main() {
    int values[]{3, 1, 2, 1};
    bubble_sort(values, values + 4);
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    bubble_sort(values, values + 4, Greater<int>{});
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
