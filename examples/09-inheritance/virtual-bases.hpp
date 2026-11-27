#pragma once
#include <string>

#include "person.hpp"

class Employee : virtual public Person {
public:
    Employee(const std::string& name, int year_of_birth, int salary)
        : Person(name, year_of_birth), salary_(salary) {}

    int Income() const { return salary_; }

private:
    int salary_;
};

class Student : virtual public Person {
public:
    Student(const std::string& name, int year_of_birth,
            const std::string& university)
        : Person(name, year_of_birth), university_(university) {}

    const std::string& University() const { return university_; }

private:
    std::string university_;
};
