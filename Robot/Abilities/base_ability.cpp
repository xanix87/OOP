#include "base_ability.h"

void BaseAbility::Upgrade() {
    level_++;
}

int BaseAbility::Level() const {
    return level_;
}

int BaseAbility::EnergyPerAbility() const {
    return kBaseEnergyPerAbility;
}

bool BaseAbility::CanUse(int energy) const {
    return energy >= EnergyPerAbility();
}
