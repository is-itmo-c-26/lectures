#include <iostream>

struct Base {
    Base() { initialize(); }
    virtual ~Base() = default;
    virtual void run() = 0;

    void initialize() {
        run();  // UB при вызове из конструктора Base.
    }
};
struct Derived : Base {
    void run() override { std::cout << "Derived\n"; }
};

int main() {
    Derived object;  // Не запускать: конструктор приводит к UB.
}
