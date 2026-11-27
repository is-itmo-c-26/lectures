#pragma once
#include <string>

class Person {
public:
    Person(const std::string& name, int year_of_birth)
        : name_(name), year_of_birth_(year_of_birth) {}

    const std::string& Name() const { return name_; }
    int AgeIn(int year) const { return year - year_of_birth_; }

private:
    std::string name_;
    int year_of_birth_;
};
