#include "pair-with-conversion.hpp"
#include <iostream>

int main() {
    Pair<int, float> source{10, 11.25f};
    Pair<double, double> destination;
    destination = source;
    std::cout << destination.first() << ' ' << destination.second() << '\n';
}
