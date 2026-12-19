constexpr int twice(int value) {
    return 2 * value;
}

template<auto Transform>
constexpr int apply(int value) {
    if constexpr (Transform == nullptr) {
        return value;
    } else {
        return Transform(value);
    }
}

int main() {
    static_assert(apply<&twice>(3) == 6);
    static_assert(apply<nullptr>(3) == 3);
}
