#ifndef SLOWDOWN_H_
#define SLOWDOWN_H_

#include <string>

#include "status.h"

class Robot;

class Slowdown : public Status {
public:
    Slowdown(int moves);
    void Update(Robot*) override;
    int CountMoves() const;
    void Merge(Status* other) override;
    bool IsFinish() const override;
    std::string Code() const override;
private:
    int count_moves_;
};

#endif