#pragma once
#include <iostream>

class Base {
public:
    virtual void identify() const { std::cout << "Base\n"; }
protected:
    ~Base() = default;
};

class Derived : public Base {
public:
    void identify() const override { std::cout << "Derived\n"; }
};
