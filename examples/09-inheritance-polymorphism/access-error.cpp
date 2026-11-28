#include "person.hpp"

class Student : public Person {
public:
    using Person::Person;
    const std::string& student_name() const {
        return name_;  // Ошибка: private-член Person.
    }
};
