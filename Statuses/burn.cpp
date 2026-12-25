#include "burn.h"

#include <string>

#include "robot.h"

Burn::Burn(int moves, bool from_player) : count_moves_(moves) {
    if (count_moves_ < 0) count_moves_ = 0;
    flag_from_player_ = from_player;
}

bool Burn::FromPlayer() const {
    return flag_from_player_;
}

void Burn::Update(Robot* robot) {
    if (count_moves_ > 0) {
        count_moves_--;
        robot->TakeDamage(kBurnPerMove);
    }
}

int Burn::CountMoves() const {
    return count_moves_;
}

void Burn::Merge(Status* other) {
    Burn* other_burn = dynamic_cast<Burn*>(other);
    if (other_burn) {
        count_moves_ += other_burn->CountMoves();
        if (other_burn->FromPlayer()) flag_from_player_ = true;
    }
}

bool Burn::IsFinish() const {
    return CountMoves() == 0;
}

std::string Burn::Code() const {
    return "BURN";
}

Status* Burn::Clone() const {
    return new Burn(*this);
}
