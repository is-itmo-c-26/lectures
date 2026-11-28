#pragma once
#include <chrono>
#include <string>

class Person {
public:
    Person(const std::string& name, unsigned birth_year)
        : name_(name), birth_year_(birth_year) {}

    unsigned age() const {
        const auto now = std::chrono::system_clock::now();
        const std::chrono::year_month_day today{
            std::chrono::floor<std::chrono::days>(now)};
        return static_cast<int>(today.year()) - birth_year_;
    }

    const std::string& name() const { return name_; }

private:
    std::string name_;
    unsigned birth_year_;
};
