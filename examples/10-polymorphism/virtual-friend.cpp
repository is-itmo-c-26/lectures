#include "printable.hpp"
#include <iostream>

class Point : public Printable {
public:
    Point(int x, int y) : x_(x), y_(y) {}

private:
    void print(std::ostream& stream) const override {
        stream << '(' << x_ << ", " << y_ << ')';
    }
    int x_;
    int y_;
};

int main() {
    Point point{2, 3};
    const Printable& value = point;
    std::cout << value << '\n';
}
