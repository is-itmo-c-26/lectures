#include <iostream>

class Base {
public:
    Base() { std::cout << "Base()\n"; }
    ~Base() { std::cout << "~Base()\n"; }
};

class Derived : public Base {
public:
    Derived() : data_(new int[100]{}) { std::cout << "Derived()\n"; }
    ~Derived() {
        delete[] data_;
        std::cout << "~Derived()\n";
    }

private:
    int* data_;
};

// Намеренное неопределённое поведение.
int main() {
    Base* object = new Derived;
    delete object;  // деструктор Base не виртуальный
}
