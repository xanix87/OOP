#include "slowdown.h"

#include <string>

#include "robot.h"
#include "status.h"

Slowdown::Slowdown(int moves) : count_moves_(moves)
{}

void Slowdown::Update(Robot*) {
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