class Square final {
public:
    explicit Square(int side) : side_(side) {}
    int area() const { return side_ * side_; }

private:
    int side_;
};

class Rectangle : public Square {};  // Ошибка: Square — final.
