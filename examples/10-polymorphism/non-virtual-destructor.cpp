#include <iostream>
#include <vector>

class Base {
public:
    Base() { std::cout << "Base()\n"; }
    ~Base() { std::cout << "~Base()\n"; }
};

class Derived : public Base {
public:
    Derived() : data_(100) { std::cout << "Derived()\n"; }
    ~Derived() { std::cout << "~Derived()\n"; }

private:
    std::vector<int> data_;  // 100 чисел в куче
};

// Намеренное неопределённое поведение.
int main() {
    Base* object = new Derived;
    delete object;  // деструктор Base не виртуальный
}
