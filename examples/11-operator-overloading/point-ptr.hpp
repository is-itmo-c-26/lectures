#pragma once

struct Point {
    int x;
    int y;
};

class PointPtr {
public:
    explicit PointPtr(Point* ptr = nullptr) : ptr_(ptr) {}
    ~PointPtr() { delete ptr_; }
    PointPtr(const PointPtr&) = delete;
    PointPtr& operator=(const PointPtr&) = delete;

    Point& operator*() const;
    Point* operator->() const;

private:
    Point* ptr_;
};
