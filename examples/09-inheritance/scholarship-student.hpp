#pragma once
#include "student.hpp"

class ScholarshipStudent : public Student {
public:
    ScholarshipStudent(const std::string& name, unsigned birth_year,
                       const std::string& university, unsigned grant)
        : Student(name, birth_year, university), grant_(grant) {}

    unsigned grant() const { return grant_; }

private:
    unsigned grant_;
};
