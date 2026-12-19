#include "comparators.hpp"
#include <cstring>
#include <iostream>

template<>
struct Less<const char*> {
    bool operator()(const char* a, const char* b) const {
        return std::strcmp(a, b) < 0;
    }
};

int main() {
    Less<const char*> before;
    std::cout << std::boolalpha << before("abc", "def") << '\n';
}
