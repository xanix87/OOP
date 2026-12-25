#ifndef RANDOM_NUMBER_H_
#define RANDOM_NUMBER_H_

#include <random>
#include <ctime>

class RandomNumber {
public:
    inline static std::minstd_rand engine{static_cast<unsigned>(std::time(nullptr))};
};

#endif
