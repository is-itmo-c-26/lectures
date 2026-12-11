#include <iostream>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main() {
    std::cout << MAX(10, 20) << '\n';

    const char words[] = "def\0abc"; // Две C-строки в одном массиве.
    const char* first = words;
    const char* second = words + 4;
    std::cout << MAX(first, second) << '\n';
}
