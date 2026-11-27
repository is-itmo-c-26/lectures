#include <iostream>
#include <string>

class Shape {
public:
    std::string Name() const { return "shape"; }
};

class Circle : public Shape {
public:
    std::string Name() const { return "circle"; }
};

void PrintName(const Shape& shape) { std::cout << shape.Name() << '\n'; }

int main() {
    const Circle circle;
    std::cout << circle.Name() << '\n';
    PrintName(circle);
}
