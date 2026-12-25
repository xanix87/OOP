#ifndef INFINITE_LEVELS_H_
#define INFINITE_LEVELS_H_

#include "random_levels.h"

class InfiniteLevels : public RandomLevels<0> {
public:
    std::unique_ptr<GameState> Create(int w, int h, int level, Difficulty difficulty);
};

#endif
