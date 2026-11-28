#pragma once
#include "employee.hpp"
#include "scholarship-student.hpp"

class Intern : public Employee, public ScholarshipStudent {
public:
    Intern(const std::string& name, unsigned birth_year,
           const std::string& university, unsigned grant,
           unsigned salary)
        : Employee(name, birth_year, salary),
          ScholarshipStudent(name, birth_year, university, grant) {}
};
