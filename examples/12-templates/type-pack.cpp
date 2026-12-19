#include <cstddef>

template<class... Types>
constexpr std::size_t total_bytes = (0 + ... + sizeof(Types));

int main() {
    static_assert(total_bytes<> == 0);
    static_assert(total_bytes<int, char> == sizeof(int) + sizeof(char));
}
