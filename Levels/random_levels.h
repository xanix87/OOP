#ifndef RANDOM_LEVELS_H_
#define RANDOM_LEVELS_H_

#include "spawner.h"

template<int count>
class RandomLevels {
public:
    static constexpr int kCount = count;

    std::unique_ptr<GameState> Create(int w, int h, int level, Difficulty difficulty);
};

#endif
