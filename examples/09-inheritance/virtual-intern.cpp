#include <iostream>
#include <string>

#include "virtual-bases.hpp"

class Intern : public Employee, public Student {
public:
    Intern(const std::string& name, int year_of_birth,
           const std::string& university, int salary)
        : Person(name, year_of_birth),  // общий Person создаёт Intern
          Employee(name, year_of_birth, salary),
          Student(name, year_of_birth, university) {}
};

int main() {
    const Intern intern{"Ivan Ivanov", 2006, "ITMO", 50000};
    std::cout << intern.Name() << '\n';  // Person один, вызов однозначен
    std::cout << std::boolalpha
              << (&intern.Employee::Name() == &intern.Student::Name()) << '\n';
}
