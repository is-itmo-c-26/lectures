#pragma once

template<class T1, class T2>
template<class U1, class U2>
Pair<T1, T2>& Pair<T1, T2>::operator=(const Pair<U1, U2>& other) {
    first_ = other.first();
    second_ = other.second();
    return *this;
}
