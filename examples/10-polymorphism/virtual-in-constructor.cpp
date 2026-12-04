#include <iostream>

class Base {
public:
    Base() { Print(); }
    virtual ~Base() { Print(); }
    virtual void Print() const { std::cout << "Base\n"; }
};

class Derived : public Base {
public:
    void Print() const override { std::cout << "Derived\n"; }
};

int main() {
    const Derived derived;
    derived.Print();
}
