#include <iostream>
#include <string>

template<class T>
struct Box {
    T value{};

    void reset() {
        value.clear();
    }
};

int main() {
    Box<int> number{42};
    std::cout << number.value << '\n';
    // number.reset(); // Ошибка: у int нет clear().

    Box<std::string> text{"hello"};
    text.reset();
    std::cout << std::boolalpha << text.value.empty() << '\n';
}
