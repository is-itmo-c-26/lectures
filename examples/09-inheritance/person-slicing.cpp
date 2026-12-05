#include "scholarship-student.hpp"
#include <iostream>

int main() {
    ScholarshipStudent student{"Ivan", 2007, "ITMO", 20000};
    Person copy = student;
    const Person& reference = student;

    std::cout << copy.name() << ' ' << copy.age() << '\n';
    std::cout << std::boolalpha << (&reference == &student) << '\n';
    std::cout << (&copy == &reference) << '\n';
}
