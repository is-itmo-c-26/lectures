#include "pair-output.hpp"
#include <iostream>
#include <string>

int main() {
    Pair<int, float> numbers{10, 11.2f};
    Pair<std::string, int> record{"qwerty", 23};
    std::cout << numbers << '\n' << record << '\n';
}
