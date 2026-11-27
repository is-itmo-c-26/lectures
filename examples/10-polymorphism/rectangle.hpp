#pragma once
#include <string>

#include "shape.hpp"

class Rectangle : public Shape {
public:
    Rectangle(double width, double height) : width_(width), height_(height) {}

    std::string Name() const override { return "rectangle"; }
    double Area() const override { return width_ * height_; }

private:
    double width_;
    double height_;
};
