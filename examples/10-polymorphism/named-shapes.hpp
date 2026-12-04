#pragma once
#include <string>

class Shape {
public:
    virtual ~Shape() = default;
    virtual std::string Name() const { return "shape"; }
};

class Circle : public Shape {
public:
    std::string Name() const override { return "circle"; }
};

class Square : public Shape {
public:
    std::string Name() const override { return "square"; }
};
