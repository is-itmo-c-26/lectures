#include <iostream>

struct Person {
    explicit Person(unsigned id) : id(id) {}
    unsigned id;
};
struct Employee : virtual Person {
    Employee() : Person(1) {}
};
struct Student : virtual Person {
    Student() : Person(2) {}
};
struct Intern : Employee, Student {
    Intern() : Person(42) {}
};

int main() {
    Intern intern;
    const Person* worker = static_cast<const Employee*>(&intern);
    const Person* student = static_cast<const Student*>(&intern);
    std::cout << intern.id << '\n';
    std::cout << std::boolalpha << (worker == student) << '\n';
}
