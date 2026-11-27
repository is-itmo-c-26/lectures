#include <iostream>

#include "student.hpp"

int main() {
    const Student student{"Ivan Ivanov", 2006, "ITMO"};
    const Person person = student;  // копируется только часть Person
    std::cout << person.Name() << '\n';
    std::cout << sizeof(student) << " -> " << sizeof(person) << '\n';
}
