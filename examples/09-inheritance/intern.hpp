#pragma once
#include <string>

#include "employee.hpp"
#include "student.hpp"

class Intern : public Employee, public Student {
public:
    Intern(const std::string& name, int year_of_birth,
           const std::string& university, int salary)
        : Employee(name, year_of_birth, salary),
          Student(name, year_of_birth, university) {}
};
