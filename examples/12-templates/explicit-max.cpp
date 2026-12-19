#include "explicit-max.hpp"

template<class T>
T max_value(T a, T b) {
    return a > b ? a : b;
}

template int max_value<int>(int, int);
