struct Point {
    int x;
    int y;
};

template<Point Center, double Radius>
constexpr bool contains(Point point) {
    static_assert(Radius >= 0);
    const double dx = static_cast<double>(point.x) - Center.x;
    const double dy = static_cast<double>(point.y) - Center.y;
    return dx * dx + dy * dy <= Radius * Radius;
}

int main() {
    static_assert(contains<Point{1, 2}, 2.5>({3, 3}));
    static_assert(!contains<Point{1, 2}, 2.5>({4, 2}));
}
