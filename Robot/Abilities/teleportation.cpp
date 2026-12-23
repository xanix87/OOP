#include "teleportation.h"

#include <algorithm>
#include <cstdlib>
#include <string>

#include "ability.h"
#include "ability_parameters.h"
#include "point.h"
#include "robot.h"

bool Teleportation::Use(const AbilityParameters& parameters) {
    if (parameters.caster == nullptr || !parameters.caster->IsAlive()) return false;
    if (!CanUse(parameters.caster->Energy())) return false;

    Point position = parameters.caster->Position();
    int caster_x = position.X();
    int caster_y = position.Y();
    int new_x = parameters.target.X();
    int new_y = parameters.target.Y();
    int dist = std::abs(caster_x - new_x) + std::abs(caster_y - new_y);
    if (dist > kRadiusTeleportation || dist == 0) return false;

    parameters.caster->ReduceEnergy(EnergyPerAbility());
    parameters.caster->ChangePosition(new_x, new_y);
    return true;
}

void Teleportation::Upgrade() {
    level_++;
}

int Teleportation::Level() const {
    return level_;
}

std::string Teleportation::Code() const {
    return "TP";
}

int Teleportation::EnergyPerAbility() const {
    return std::max(0, kBaseEnergyPerAbility - kEnergyPerLevel * (level_ - 1));
}

int Teleportation::AbilityRadius() const {
    return kRadiusTeleportation;
}