#include "infinite_levels.h"

std::unique_ptr<GameState> InfiniteLevels::Create(int w, int h, int level, Difficulty difficulty) {
    std::unique_ptr<GameState> state = RandomLevels<0>::Create(w, h, level, difficulty);
    if (state) state->mode = 3;
    return state;
}
