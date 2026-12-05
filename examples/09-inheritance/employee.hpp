#pragma once
#include "person.hpp"

class Employee : public Person {
public:
    Employee(const std::string& name, unsigned birth_year,
             unsigned salary)
        : Person(name, birth_year), salary_(salary) {}

    unsigned salary() const { return salary_; }

private:
    unsigned salary_;
};
