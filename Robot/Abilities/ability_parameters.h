#ifndef ABILITY_PARAMETERS_H_
#define ABILITY_PARAMETERS_H_

#include <vector>

#include "point.h"

class Robot;

struct AbilityParameters {
    Robot* caster = nullptr;
    Point target = Point(-1, -1);
    std::vector<Robot*> robots;
};

#endif