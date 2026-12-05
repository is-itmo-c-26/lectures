#pragma once

class Rectangle {
public:
    int width() const { return width_; }
    int height() const { return height_; }
    void set_width(int value) { width_ = value; }

private:
    int width_ = 4;
    int height_ = 4;
};
