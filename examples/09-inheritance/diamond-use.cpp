#include "intern.hpp"

int main() {
    Intern intern{"Ivan", 2007, "ITMO", 20000, 50000};
    intern.hello();
    std::cout << intern.Employee::name() << '\n';
    std::cout << intern.ScholarshipStudent::name() << '\n';
    const Person* worker = static_cast<const Employee*>(&intern);
    const Person* student = static_cast<const Student*>(&intern);
    std::cout << std::boolalpha << (worker == student) << '\n';
    std::cout << intern.salary() + intern.grant() << '\n';
}
