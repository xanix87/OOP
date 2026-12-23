#ifndef FIELD_H_
#define FIELD_H_

#include <vector>

#include "cell.h"
#include "point.h"
#include "robot.h"

class Field {
public:
    Field(int width, int height);
    ~Field();
    Field(const Field&) = delete;
    Field& operator=(const Field&) = delete;

    int Width() const;
    int Height() const;

    bool InBounds(int x, int y) const;
    Point RandomEmptyPosition() const;
    const Cell& At(int x, int y) const;

    Cell& At(int x, int y);
    void GenerateWalls(int count);
    void SetRobot(Robot* robot);
    void RemoveRobot(Robot* robot);
private:
    int width_;
    int height_;
    std::vector<std::vector<Cell>> field_;
};

#endif