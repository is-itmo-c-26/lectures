#include <iostream>
#include <vector>

class Base {
public:
    Base() { std::cout << "Base()\n"; }
    virtual ~Base() { std::cout << "~Base()\n"; }
};

class Derived : public Base {
public:
    Derived() : data_(100) { std::cout << "Derived()\n"; }
    ~Derived() override { std::cout << "~Derived()\n"; }

private:
    std::vector<int> data_;  // 100 чисел в куче
};

int main() {
    Base* object = new Derived;
    delete object;
}
