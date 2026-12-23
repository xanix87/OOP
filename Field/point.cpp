#include "point.h"

#include <cstdlib>

Point::Point(int x, int y) : x_(x), y_(y) {}

int Point::X() const {
    return x_;
}

int Point::Y() const {
    return y_;
}

void Point::ChangeCoordinates(int new_x, int new_y) {
    x_ = new_x;
    y_ = new_y;
}

int Point::DistanceTo(const Point& other) const {
    return std::abs(x_ - other.X()) + std::abs(y_ - other.Y());
}