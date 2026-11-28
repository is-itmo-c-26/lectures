#pragma once
#include <memory>

class Shape {
public:
    virtual ~Shape() = default;
    virtual int area() const = 0;
    virtual std::unique_ptr<Shape> clone() const = 0;

protected:
    Shape() = default;
    Shape(const Shape&) = default;
    Shape& operator=(const Shape&) = default;
    Shape(Shape&&) = default;
    Shape& operator=(Shape&&) = default;
};
