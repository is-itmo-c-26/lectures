#include <iostream>

template<class T>
void print_value(T value = 0) {
    std::cout << value << '\n';
}

int main() {
    print_value<int>();
    // print_value(); // Ошибка: нельзя вывести T из значения по умолчанию.
}
