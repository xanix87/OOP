#include "slowdown.h"

#include <string>

#include "robot.h"
#include "status.h"

Slowdown::Slowdown(int moves, bool first_turn) : count_moves_(moves), flag_first_turn_(first_turn)
{}

void Slowdown::Update(Robot*) {
    if (flag_first_turn_) {
        flag_first_turn_ = false;
        return;
    }
    if (count_moves_ > 0) {
        count_moves_--;
    }
}

int Slowdown::CountMoves() const {
    return count_moves_;
}

void Slowdown::Merge(Status* other) {
    Slowdown* other_slowdown = dynamic_cast<Slowdown*>(other);
    if (other_slowdown) {
        count_moves_ += other_slowdown->CountMoves();
    }
}

bool Slowdown::IsFinish() const {
    return CountMoves() == 0;
}

std::string Slowdown::Code() const {
    return "SLOW";
}

Status* Slowdown::Clone() const {
    return new Slowdown(*this);
}

bool Slowdown::FirstTurn() const {
    return flag_first_turn_;
}
