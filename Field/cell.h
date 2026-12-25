#ifndef CELL_H_
#define CELL_H_

#include <vector>

#include "robot.h"
#include "status.h"

struct Cell {
    bool is_visible = false;
    bool is_wall = false;
    Robot* robot = nullptr;
    std::vector<Status*> statuses;

    void ApplyStatuses();
};

#endif