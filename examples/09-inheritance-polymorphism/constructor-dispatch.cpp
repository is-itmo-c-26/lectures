#include <iostream>

struct Base {
    Base() { identify(); }
    virtual ~Base() { identify(); }
    virtual void identify() const { std::cout << "Base\n"; }
};

struct Derived : Base {
    void identify() const override { std::cout << "Derived\n"; }
};

int main() {
    Derived object;
    object.identify();
}
