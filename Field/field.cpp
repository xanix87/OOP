#include "random_number.h"
#include "field.h"

#include <cstdlib>
#include <stdexcept>
#include <vector>

#include "cell.h"
#include "point.h"
#include "robot.h"

Field::Field(int width, int height)
    : width_(width),
      height_(height) {
    if (width <= 5 || width >= 100 || height <= 5 || height >= 100) {
        throw std::invalid_argument("Field: width and height");
    }
    
    field_.assign(height, std::vector<Cell>(width));
}

Field::~Field() {
    for (int y = 0; y < height_; y++) {
        for (int x = 0; x < width_; x++) {
            Cell& cell = field_[y][x];
            
            for (Status* status : cell.statuses) {
                delete status;
            }
        }
    }
}

int Field::Width() const {
    return width_;
}

int Field::Height() const {
    return height_;
}

bool Field::InBounds(int x, int y) const {
    return x >= 0 && x < Width() && y >= 0 && y < Height();
}

Point Field::RandomEmptyPosition() const {
    const int kMaxAttempts = 1000;

    for (int i = 0; i < kMaxAttempts; i++) {
        int x = RandomNumber::engine() % Width();
        int y = RandomNumber::engine() % Height();
        const Cell& cell = At(x, y);
        if (cell.robot == nullptr && !cell.is_wall) {
            return {x, y};
        }
    }
    throw std::runtime_error("Field is full");
}

const Cell& Field::At(int x, int y) const {
    if (!InBounds(x, y)) {
        throw std::out_of_range("Field: x or y");
    }
    return field_[y][x];
}

Cell& Field::At(int x, int y) {
    if (!InBounds(x, y)) {
        throw std::out_of_range("Field: x or y");
    }
    return field_[y][x];
}

void Field::GenerateWalls(int count) {
    if (count > Width() * Height() / 2) {
        throw std::invalid_argument("Field: too many walls");
    }

    for (int i = 0; i < count; i++) {
        Point position = RandomEmptyPosition();
        int x = position.X();
        int y = position.Y();
        At(x, y).is_wall = true;
    }
}

void Field::SetRobot(Robot* robot) {
    Point position = robot->Position();
    At(position.X(), position.Y()).robot = robot;
}

void Field::RemoveRobot(Robot* robot) {
    Point position = robot->Position();
    At(position.X(), position.Y()).robot = nullptr;
}