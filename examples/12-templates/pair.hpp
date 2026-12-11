#pragma once

template<typename T1, typename T2>
class Pair {
public:
    Pair() = default;
    Pair(const T1& first, const T2& second)
        : first_(first), second_(second) {}

    const T1& first() const { return first_; }
    const T2& second() const { return second_; }

private:
    T1 first_{};
    T2 second_{};
};
