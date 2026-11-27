#include <iostream>

class Base {
public:
    Base() { std::cout << "Base()\n"; }
    virtual ~Base() { std::cout << "~Base()\n"; }
};

class Derived : public Base {
public:
    Derived() : data_(new int[100]{}) { std::cout << "Derived()\n"; }
    ~Derived() override {
        delete[] data_;
        std::cout << "~Derived()\n";
    }

private:
    int* data_;
};

int main() {
    Base* object = new Derived;
    delete object;
}
