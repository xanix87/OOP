#ifndef SLOWDOWN_H_
#define SLOWDOWN_H_

#include <string>

#include "status.h"

class Robot;

class Slowdown : public Status {
public:
    Status* Clone() const override;
    Slowdown(int moves, bool first_turn = true);
    void Update(Robot*) override;
    int CountMoves() const;
    void Merge(Status* other) override;
    bool IsFinish() const override;
    std::string Code() const override;
    bool FirstTurn() const;
private:
    int count_moves_;
    bool flag_first_turn_ = true;
};

#endif