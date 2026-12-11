#include "array.hpp"
#include "bubble-sort.hpp"
#include "factorial.hpp"
#include "fibonacci.hpp"
#include "function-templates.hpp"
#include "pair-output.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <sstream>
#include <string>
#include <type_traits>

struct Item {
    int key;
    char label;
};

struct ByKey {
    bool operator()(const Item& a, const Item& b) const {
        return a.key < b.key;
    }
};

int main() {
    int smaller = 10;
    int larger = 20;
    assert(&maximum(smaller, larger) == &larger);
    assert(&maximum(larger, smaller) == &larger);
    int equal = 20;
    assert(&maximum(larger, equal) == &equal);
    std::string first = "def";
    std::string second = "abc";
    assert(maximum(first, second) == "def");

    Pair<int, double> empty_pair;
    assert(empty_pair.first() == 0 && empty_pair.second() == 0.0);
    Pair record{std::string{"qwerty"}, 23};
    static_assert(std::is_same_v<decltype(record), Pair<std::string, int>>);
    static_assert(!std::is_assignable_v<Pair<double, double>&, Pair<int, float>>);
    Pair<std::string, int> copy;
    copy = record;
    std::ostringstream stream;
    stream << copy;
    assert(stream.str() == "Pair(qwerty, 23)");

    Array<int, 3> array;
    assert(array.size() == 3);
    assert(array[0] == 0 && array[2] == 0);
    array[2] = 42;
    const auto& view = array;
    static_assert(std::is_same_v<decltype(view[0]), const int&>);
    assert(view[2] == 42);
    constexpr Array<int, 1> single_element;
    static_assert(single_element.size() == 1);

    // Enumerate short arrays to check duplicates, ordering and both policies.
    for (int encoded = 0; encoded < 81; ++encoded) {
        std::array<int, 4> actual;
        int digits = encoded;
        for (int& value : actual) {
            value = digits % 3 - 1;
            digits /= 3;
        }
        auto expected = actual;
        std::sort(expected.begin(), expected.end());
        bubble_sort(actual.data(), actual.data() + actual.size());
        assert(actual == expected);
        std::reverse(expected.begin(), expected.end());
        bubble_sort<int, Greater<int>>(actual.data(), actual.data() + actual.size());
        assert(actual == expected);
    }
    int single = 7;
    bubble_sort(&single, &single);
    bubble_sort(&single, &single + 1);
    bubble_sort<int>(nullptr, nullptr);
    assert(single == 7);

    // Equal keys must preserve their original relative order.
    Item items[]{{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}};
    bubble_sort(items, items + 4, ByKey{});
    assert(items[0].label == 'b' && items[1].label == 'd');
    assert(items[2].label == 'a' && items[3].label == 'c');

    static_assert(Factorial<0>::value == 1);
    static_assert(Factorial<20>::value == 2432902008176640000ULL);
    static_assert(Fibonacci<0>::value == 0 && Fibonacci<1>::value == 1);
    static_assert(Fibonacci<93>::value == 12200160415121876738ULL);
}
