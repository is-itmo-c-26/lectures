#include <iostream>

#include "intern.hpp"

int main() {
    const Intern intern{"Ivan Ivanov", 2006, "ITMO", 50000};
    intern.Introduce();                    // OK: только в Student
    std::cout << intern.Income() << '\n';  // OK: только в Employee
    std::cout << intern.Name() << '\n';    // ошибка: какой Person?
}
