#include "heal_myself.h"

#include <string>

#include "ability.h"
#include "ability_parameters.h"
#include "robot.h"
#include "shield.h"

bool HealMyself::Use(const AbilityParameters& parameters) {
    if (parameters.caster == nullptr || !parameters.caster->IsAlive()) return false;
    if (!CanUse(parameters.caster->Energy())) return false;

    parameters.caster->ReduceEnergy(EnergyPerAbility());
    int heal = kHealAmount + kHealPerLevel * (level_ - 1);
    int shield = (parameters.caster->Health() + heal) - parameters.caster->MaxHealth();
    if (shield > 0) parameters.caster->AddStatus(new Shield(shield));
    parameters.caster->HealthRegen(heal);
    return true;
}

void HealMyself::Upgrade() {
    level_++;
}

int HealMyself::Level() const {
    return level_;
}

std::string HealMyself::Code() const {
    return "HM";
}

int HealMyself::AbilityRadius() const {
    return 0;
}