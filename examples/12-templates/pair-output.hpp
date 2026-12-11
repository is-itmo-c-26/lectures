#pragma once
#include "pair.hpp"
#include <ostream>

template<typename T1, typename T2>
std::ostream& operator<<(std::ostream& stream, const Pair<T1, T2>& pair) {
    return stream << "Pair(" << pair.first() << ", " << pair.second() << ')';
}
