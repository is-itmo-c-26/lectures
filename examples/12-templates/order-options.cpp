enum class Order { ascending, descending };

template<Order Direction, bool Strict>
constexpr bool in_order(int a, int b) {
    if (a == b) {
        return !Strict;
    }
    return Direction == Order::ascending ? a < b : a > b;
}

int main() {
    static_assert(in_order<Order::descending, true>(5, 3));
    static_assert(in_order<Order::ascending, false>(3, 3));
    static_assert(!in_order<Order::ascending, true>(3, 3));
}
