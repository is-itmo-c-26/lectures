#pragma once
#include <string>

#include "person.hpp"

class Employee : public Person {
public:
    Employee(const std::string& name, int year_of_birth, int salary)
        : Person(name, year_of_birth), salary_(salary) {}

    int Income() const { return salary_; }

private:
    int salary_;
};
