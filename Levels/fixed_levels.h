#ifndef FIXED_LEVELS_H_
#define FIXED_LEVELS_H_

#include "game_state.h"

class FixedLevels {
public:
    static constexpr int kCount = 3;
    std::unique_ptr<GameState> Create(int w, int h, int level, Difficulty difficulty);
};

#endif
