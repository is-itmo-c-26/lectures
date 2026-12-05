#include "scholarship-student.hpp"

void greet(const Student& student) {
    student.hello();
}

int main() {
    ScholarshipStudent student{"Ivan", 2007, "ITMO", 20000};
    greet(student);
    const Person& person = student;
    std::cout << person.name() << ' ' << person.age() << '\n';
    std::cout << student.grant() << '\n';
}
