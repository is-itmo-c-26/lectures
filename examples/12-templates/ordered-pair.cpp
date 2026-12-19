#include "pair.hpp"
#include <iostream>
#include <utility>

template<template<class, class> class P, class T>
P<T, T> ordered_pair(T a, T b) {
    if (b < a) {
        return {b, a};
    }
    return {a, b};
}

int main() {
    auto custom = ordered_pair<Pair>(7, 3);
    auto standard = ordered_pair<std::pair>(7, 3);
    std::cout << custom.first() << ' ' << standard.first << '\n';
}
