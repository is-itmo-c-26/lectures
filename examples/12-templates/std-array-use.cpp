#include <array>
#include <iostream>

int main() {
    std::array<int, 3> values{10, 20, 30};
    std::cout << values[0] << ' ' << values.size() << '\n';

    std::array<int, 0> empty;
    std::cout << std::boolalpha << empty.empty() << '\n';
}
