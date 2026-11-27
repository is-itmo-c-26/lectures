#include <iostream>
#include <vector>

#include "circle.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "square.hpp"

int main() {
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle{1.0});
    shapes.push_back(new Rectangle{2.0, 3.0});
    shapes.push_back(new Square{2.0});

    for (const Shape* shape : shapes) {
        std::cout << shape->Name() << ": " << shape->Area() << '\n';
    }
    for (const Shape* shape : shapes) {
        delete shape;  // вызовет нужный деструктор: ~Shape() виртуальный
    }
}
