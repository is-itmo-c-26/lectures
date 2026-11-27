#include <iostream>

struct Plain {
    int value;
    void Print() const { std::cout << value << '\n'; }
};

struct Polymorphic {
    int value;
    virtual void Print() const { std::cout << value << '\n'; }
};

int main() {
    std::cout << "Plain:       " << sizeof(Plain) << '\n';
    std::cout << "Polymorphic: " << sizeof(Polymorphic) << '\n';
}
