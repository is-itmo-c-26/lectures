#pragma once
#include "cloneable-shape.hpp"

class Rectangle final : public Shape {
public:
    Rectangle(int width, int height)
        : width_(width), height_(height) {}
    int area() const override { return width_ * height_; }
    void set_width(int width) { width_ = width; }
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Rectangle>(*this);
    }

private:
    int width_;
    int height_;
};
