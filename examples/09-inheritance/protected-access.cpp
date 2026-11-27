#include <iostream>
#include <string>

class Person {
public:
    Person(const std::string& name, int year_of_birth)
        : name_(name), year_of_birth_(year_of_birth) {}

protected:
    std::string name_;
    int year_of_birth_;
};

class Student : public Person {
public:
    Student(const std::string& name, int year_of_birth)
        : Person(name, year_of_birth) {}

    void Introduce() const { std::cout << "Hello, I'm " << name_ << '\n'; }
    void SetYearOfBirth(int year) { year_of_birth_ = year; }
};

int main() {
    Student student{"Ivan Ivanov", 2006};
    student.Introduce();
    student.SetYearOfBirth(3000);  // Person не может это проверить
}
