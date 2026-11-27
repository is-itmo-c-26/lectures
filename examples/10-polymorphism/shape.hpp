#pragma once
#include <string>

class Shape {
public:
    virtual ~Shape() = default;
    virtual std::string Name() const = 0;
    virtual double Area() const = 0;
};
