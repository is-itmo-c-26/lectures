#include <iostream>

#include "student.hpp"

void PrintName(const Person& person) { std::cout << person.Name() << '\n'; }

int main() {
    const Student student{"Ivan Ivanov", 2006, "ITMO"};
    PrintName(student);              // Student — это Person
    const Person& person = student;  // ссылка, без копирования
    std::cout << person.AgeIn(2026) << '\n';
}
