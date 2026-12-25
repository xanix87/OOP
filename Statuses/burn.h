#ifndef BURN_H_
#define BURN_H_

#include <string>

#include "status.h"

class Robot;

class Burn : public Status {
public:
    Status* Clone() const override;
    Burn(int moves, bool from_player = false);
    bool FromPlayer() const;
    void Update(Robot* robot) override;
    int CountMoves() const;
    void Merge(Status* other) override;
    bool IsFinish() const override;
    std::string Code() const override;
private:
    static constexpr int kBurnPerMove = 5;
    int count_moves_;
    bool flag_from_player_;
};

#endif