#include <iostream>

#include "student.hpp"

int main() {
    const Student student{"Ivan Ivanov", 2006, "ITMO"};
    std::cout << student.Name() << '\n';        // метод Person
    std::cout << student.AgeIn(2026) << '\n';   // метод Person
    std::cout << student.University() << '\n';  // метод Student
    student.Introduce();                        // метод Student
}
