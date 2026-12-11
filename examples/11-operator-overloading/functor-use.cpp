#include <algorithm>
#include <iostream>
#include <vector>

#include "multiplier.hpp"

int main() {
    const Multiplier twice{2};
    std::cout << twice(21) << '\n';

    std::vector<int> values{1, 2, 3};
    std::transform(values.begin(), values.end(), values.begin(),
                   Multiplier{10});
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
