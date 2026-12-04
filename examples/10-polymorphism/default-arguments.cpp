#include <iostream>

class Base {
public:
    virtual void Print(int value = 1) const {
        std::cout << "Base: " << value << '\n';
    }
};

class Derived : public Base {
public:
    void Print(int value = 2) const override {
        std::cout << "Derived: " << value << '\n';
    }
};

int main() {
    const Derived derived;
    const Base& base = derived;
    base.Print();     // значение по умолчанию из Base
    derived.Print();  // значение по умолчанию из Derived
}
