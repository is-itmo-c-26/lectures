#include <iostream>
#include <string>

#include "intern.hpp"

int main() {
    const Intern intern{"Ivan Ivanov", 2006, "ITMO", 50000};
    const std::string& first = intern.Employee::Name();
    const std::string& second = intern.Student::Name();
    std::cout << first << ", " << second << '\n';
    std::cout << std::boolalpha << (&first == &second) << '\n';
}
