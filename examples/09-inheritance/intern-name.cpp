#include <iostream>
#include <string>

#include "employee.hpp"
#include "student.hpp"

class Intern : public Employee, public Student {
public:
    Intern(const std::string& name, int year_of_birth,
           const std::string& university, int salary)
        : Employee(name, year_of_birth, salary),
          Student(name, year_of_birth, university) {}

    // Сами выбираем, какой Person отвечает за имя
    const std::string& Name() const { return Employee::Name(); }
};

int main() {
    const Intern intern{"Ivan Ivanov", 2006, "ITMO", 50000};
    std::cout << intern.Name() << ": " << intern.Income() << '\n';
}
