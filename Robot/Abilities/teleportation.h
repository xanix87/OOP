#ifndef TELEPORTATION_H_
#define TELEPORTATION_H_

#include <string>

#include "ability.h"
#include "ability_parameters.h"

class Teleportation : public Ability {
public:
    bool Use(const AbilityParameters& parameters) override;
    void Upgrade() override;
    int Level() const override;
    std::string Code() const override;
    int EnergyPerAbility() const override;
    int AbilityRadius() const override;
private:
    static constexpr int kBaseEnergyPerAbility = 30;
    static constexpr int kRadiusTeleportation = 5;
    static constexpr int kEnergyPerLevel = 5;
    int level_ = 1;
};

#endif