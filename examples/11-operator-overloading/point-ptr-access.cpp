#include <cassert>

#include "point-ptr.hpp"

Point& PointPtr::operator*() const {
    assert(ptr_ != nullptr);
    return *ptr_;
}

Point* PointPtr::operator->() const {
    assert(ptr_ != nullptr);
    return ptr_;
}
