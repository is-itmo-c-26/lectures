#include <iostream>

class Square {
public:
    explicit Square(int side) : side_(side) {}
    int Side() const { return side_; }

private:
    int side_;
};

class Rectangle : public Square {
public:
    Rectangle(int width, int height) : Square(width), height_(height) {}
    int Height() const { return height_; }

private:
    int height_;
};

int Area(const Square& square) { return square.Side() * square.Side(); }

int main() {
    const Rectangle rectangle{2, 5};
    std::cout << Area(rectangle) << '\n';
}
