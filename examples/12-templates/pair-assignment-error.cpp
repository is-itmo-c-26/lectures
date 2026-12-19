#include "pair.hpp"

int main() {
    Pair<int, float> source{10, 11.2f};
    Pair<double, double> destination;
    destination = source;
}
