#include <iostream>
#include <string_view>

struct Base {
    void f(int value) const {
        std::cout << "Base int: " << value << '\n';
    }
    void f(std::string_view value) const {
        std::cout << "Base text: " << value << '\n';
    }
};
struct Derived : Base {
    using Base::f;
    void f(int value) const {
        std::cout << "Derived int: " << value << '\n';
    }
};

int main() {
    Derived object;
    object.f(42);
    object.f("hello");
}
