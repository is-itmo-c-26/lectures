#pragma once
#include "comparators.hpp"
#include <cstddef>
#include <utility>

template<class T, class Compare = Less<T>>
void bubble_sort(T* first, T* last, Compare compare = Compare{}) {
    if (first == last) {
        return;
    }
    for (std::ptrdiff_t count = last - first; count > 1; --count) {
        for (std::ptrdiff_t i = 0; i + 1 < count; ++i) {
            if (compare(first[i + 1], first[i])) {
                std::swap(first[i], first[i + 1]);
            }
        }
    }
}
