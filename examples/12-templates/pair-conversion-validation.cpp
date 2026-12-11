#include "pair-with-conversion.hpp"
#include <cassert>

struct AssignableFromInt {
    AssignableFromInt() = default;

    AssignableFromInt& operator=(int other) {
        value = other;
        return *this;
    }

    int value{};
};

int main() {
    Pair<int, float> source{10, 11.25f};
    Pair<double, double> destination;
    destination = source;
    assert(destination.first() == 10.0 && destination.second() == 11.25);

    Pair<int, int> truncated;
    truncated = destination;
    assert(truncated.first() == 10 && truncated.second() == 11);

    Pair<int, float> same_type;
    same_type = source;
    assert(same_type.first() == 10 && same_type.second() == 11.25f);

    Pair<int, int> numbers{3, 5};
    Pair<AssignableFromInt, AssignableFromInt> assigned;
    assigned = numbers;
    assert(assigned.first().value == 3 && assigned.second().value == 5);
}
