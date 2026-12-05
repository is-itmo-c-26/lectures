#include <iostream>

struct Plain {
    int value = 0;
    int get() const { return value; }
};

struct Polymorphic {
    int value = 0;
    virtual int get() const { return value; }
};

int main() {
    std::cout << "Plain: " << sizeof(Plain) << '\n';
    std::cout << "Polymorphic: " << sizeof(Polymorphic) << '\n';
}
