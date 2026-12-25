#ifndef TELEPORTATION_H_
#define TELEPORTATION_H_

#include <string>

#include "base_ability.h"
#include "ability_parameters.h"

class Teleportation : public BaseAbility {
public:
    bool Use(const AbilityParameters& parameters) override;
    std::string Code() const override;
    int EnergyPerAbility() const override;
    int AbilityRadius() const override;
private:
    static constexpr int kRadiusTeleportation = 5;
    static constexpr int kEnergyPerLevel = 5;
};

#endif