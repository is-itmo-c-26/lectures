#pragma once
#include <cstddef>

template<typename T, std::size_t N>
class Array {
    static_assert(N > 0, "Array requires a positive size");

public:
    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }
    constexpr std::size_t size() const { return N; }

private:
    T data_[N]{};
};
