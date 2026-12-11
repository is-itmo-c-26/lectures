#pragma once
#include <iostream>

template<class T>
const T& maximum(const T& a, const T& b) {
    return a > b ? a : b;
}

template<class T>
void print(const T& value) {
    std::cout << value << '\n';
}
