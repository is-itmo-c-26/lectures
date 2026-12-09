#include <iostream>

struct Base {
    Base() { std::cout << "Base\n"; }
    virtual ~Base() { std::cout << "~Base\n"; }
};

struct Derived : Base {
    Derived() { std::cout << "Derived\n"; }
    ~Derived() override { std::cout << "~Derived\n"; }
};

int main() {
    Base* object = new Derived;
    delete object;
}
