#include "function-templates.hpp"

template<class InputIt, class UnaryFunc>
void for_each(InputIt first, InputIt last, UnaryFunc function) {
    for (; first != last; ++first) {
        function(*first);
    }
}

int main() {
    int values[]{1, 2, 3, 4, 5};
    for_each(values, values + 5, print<int>);
    for_each(values, values, print<int>); // Пустой диапазон.
}
