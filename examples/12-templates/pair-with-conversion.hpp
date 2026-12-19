#pragma once

template<class T1, class T2>
class Pair {
public:
    Pair() = default;
    Pair(const T1& first, const T2& second)
        : first_(first), second_(second) {}

    const T1& first() const { return first_; }
    const T2& second() const { return second_; }

    template<class U1, class U2>
    Pair& operator=(const Pair<U1, U2>& other);

private:
    T1 first_{};
    T2 second_{};
};

#include "pair-template-assignment.hpp"
