#include "rational.hpp"
#include <iostream>

int main() {
    Rational half{1, 2};
    float value = static_cast<float>(half);
    // float other = half;  // Ошибка компиляции. explicit запрещает неявное преобразование.
    std::cout << value << '\n';  // 0.5
}
