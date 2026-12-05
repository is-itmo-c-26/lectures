#include <iostream>

struct Base {
    virtual void print(int value = 1) const {
        std::cout << "Base: " << value << '\n';
    }
};
struct Derived : Base {
    void print(int value = 2) const override {
        std::cout << "Derived: " << value << '\n';
    }
};

int main() {
    Derived object;
    const Base& reference = object;
    reference.print();
    object.print();
}
