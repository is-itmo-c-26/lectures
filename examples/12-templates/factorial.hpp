#pragma once
#include <cstdint>

template<unsigned N>
struct Factorial {
    static_assert(N <= 20, "Factorial does not fit in uint64_t");
    static constexpr std::uint64_t value =
        N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr std::uint64_t value = 1;
};
