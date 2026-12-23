#include "burn.h"

#include <string>

#include "robot.h"

Burn::Burn(int moves) : count_moves_(moves)
{}

void Burn::Apply(Robot* robot) {
    if (robot) robot->TakeDamage(kBurnPerMove);
}

void Burn::Update(Robot* robot) {
    if (count_moves_ > 0) {
        count_moves_--;
        Apply(robot);
    }
}

int Burn::CountMoves() const {
    return count_moves_;
}

void Burn::Merge(Status* other) {
    Burn* other_burn = dynamic_cast<Burn*>(other);
    if (other_burn) {
        count_moves_ += other_burn->CountMoves();
    }
}

bool Burn::IsFinish() const {
    return CountMoves() == 0;
}

std::string Burn::Code() const {
    return "BURN";
}