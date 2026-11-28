#include <iostream>

struct Employee {
    unsigned income() const { return 50000; }
};

struct Student {
    unsigned income() const { return 20000; }
};

struct Intern : Employee, Student {
    using Employee::income;
    unsigned total() const {
        return Employee::income() + Student::income();
    }
};

int main() {
    Intern intern;
    std::cout << intern.income() << '\n';          // 50000
    std::cout << intern.Student::income() << '\n'; // 20000
    std::cout << intern.total() << '\n';           // 70000
}
