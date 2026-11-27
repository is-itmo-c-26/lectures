#pragma once
#include <iostream>
#include <string>

#include "person.hpp"

class Student : public Person {
public:
    Student(const std::string& name, int year_of_birth,
            const std::string& university)
        : Person(name, year_of_birth), university_(university) {}

    const std::string& University() const { return university_; }
    void Introduce() const {
        std::cout << "Hello, I'm " << Name() << " from " << university_ << '\n';
    }

private:
    std::string university_;
};
