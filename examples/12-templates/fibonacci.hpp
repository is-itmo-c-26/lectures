#pragma once
#include <cstdint>

template<unsigned N>
struct Fibonacci {
    static_assert(N <= 93, "Fibonacci number does not fit in uint64_t");
    static constexpr std::uint64_t value =
        Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

template<>
struct Fibonacci<0> {
    static constexpr std::uint64_t value = 0;
};

template<>
struct Fibonacci<1> {
    static constexpr std::uint64_t value = 1;
};
