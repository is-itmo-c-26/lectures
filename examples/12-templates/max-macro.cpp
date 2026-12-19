#include <iostream>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main() {
    const char* first = "def";
    const char* second = "abc";
    std::cout << MAX(first, second) << '\n';

    int x = 1;
    int result = MAX(++x, 0);
    std::cout << result << '\n';
}
