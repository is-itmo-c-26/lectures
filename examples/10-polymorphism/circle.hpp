#pragma once
#include <numbers>
#include <string>

#include "shape.hpp"

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}

    std::string Name() const override { return "circle"; }
    double Area() const override {
        return std::numbers::pi * radius_ * radius_;
    }

private:
    double radius_;
};
