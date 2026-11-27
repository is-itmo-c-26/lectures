#include <iostream>

class Shape {
public:
    virtual ~Shape() = default;

    friend std::ostream& operator<<(std::ostream& out, const Shape& shape) {
        shape.Print(out);  // виртуальный вызов
        return out;
    }

private:
    virtual void Print(std::ostream& out) const = 0;
};

class Circle : public Shape {
private:
    void Print(std::ostream& out) const override { out << "circle"; }
};

int main() {
    const Circle circle;
    const Shape& shape = circle;
    std::cout << shape << '\n';
}
