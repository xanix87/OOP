#include "random_levels.h"

template<int count>
std::unique_ptr<GameState> RandomLevels<count>::Create(int w, int h, int level, Difficulty difficulty) {
    std::unique_ptr<GameState> state = std::make_unique<GameState>(w, h);
    state->mode = 2;
    state->difficulty = difficulty;
    state->level = level;
    Spawner spawner;
    if (!spawner.SpawnAll(*state)) return nullptr;
    return state;
}

template class RandomLevels<0>;
template class RandomLevels<5>;
