#include "pair-output.hpp"
#include <iostream>

int main() {
    Pair<int, float> source{10, 11.2f};
    Pair<int, float> copy;
    std::cout << copy << '\n';
    copy = source;
    std::cout << copy << '\n';
}
