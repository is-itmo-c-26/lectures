#pragma once
#include "person.hpp"
#include <iostream>

class Student : public Person {
public:
    Student(const std::string& name, unsigned birth_year,
            const std::string& university)
        : Person(name, birth_year), university_(university) {}

    const std::string& university() const { return university_; }
    void hello() const {
        std::cout << name() << " from " << university_ << '\n';
    }

private:
    std::string university_;
};
