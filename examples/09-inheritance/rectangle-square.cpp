#include <iostream>

class Rectangle {
public:
    Rectangle(int width, int height) : width_(width), height_(height) {}
    int Width() const { return width_; }
    int Height() const { return height_; }
    void SetWidth(int width) { width_ = width; }

private:
    int width_;
    int height_;
};

class Square : public Rectangle {
public:
    explicit Square(int side) : Rectangle(side, side) {}
};

void DoubleWidth(Rectangle& rect) { rect.SetWidth(rect.Width() * 2); }

int main() {
    Square square{2};
    DoubleWidth(square);
    std::cout << square.Width() << " x " << square.Height() << '\n';
}
