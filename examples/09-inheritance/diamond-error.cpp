#include "intern.hpp"

int main() {
    Intern intern{"Ivan", 2007, "ITMO", 20000, 50000};
    std::cout << intern.name() << '\n';  // Два подобъекта Person.
}
