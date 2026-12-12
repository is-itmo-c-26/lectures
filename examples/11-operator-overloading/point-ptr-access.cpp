#include "point-ptr.hpp"
#include <cassert>

Point& PointPtr::operator*() const {
    assert(ptr_ != nullptr);
    return *ptr_;
}

Point* PointPtr::operator->() const {
    assert(ptr_ != nullptr);
    return ptr_;
}
