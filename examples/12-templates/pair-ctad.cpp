#include "pair-output.hpp"
#include <iostream>
#include <string>

int main() {
    Pair numbers{10, 11.2};
    Pair record{std::string{"qwerty"}, 23};
    std::cout << numbers << '\n' << record << '\n';
}
