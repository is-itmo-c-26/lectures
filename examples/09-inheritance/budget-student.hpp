#pragma once
#include <string>

#include "student.hpp"

// BudgetStudent — это Student, а Student — это Person
class BudgetStudent : public Student {
public:
    BudgetStudent(const std::string& name, int year_of_birth,
                  const std::string& university, int stipend)
        : Student(name, year_of_birth, university), stipend_(stipend) {}

    int Income() const { return stipend_; }

private:
    int stipend_;
};
