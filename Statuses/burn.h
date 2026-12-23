#ifndef BURN_H_
#define BURN_H_

#include <string>

#include "status.h"

class Robot;

class Burn : public Status {
public:
    Burn(int moves);
    void Apply(Robot* robot) override;
    void Update(Robot* robot) override;
    int CountMoves() const;
    void Merge(Status* other) override;
    bool IsFinish() const override;
    std::string Code() const override;
private:
    static constexpr int kBurnPerMove = 5;
    int count_moves_;
};

#endif