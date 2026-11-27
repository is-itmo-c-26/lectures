#pragma once
#include <string>

#include "shape.hpp"

class Square : public Shape {
public:
    explicit Square(double side) : side_(side) {}

    std::string Name() const override { return "square"; }
    double Area() const override { return side_ * side_; }

private:
    double side_;
};
