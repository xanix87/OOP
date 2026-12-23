#ifndef ABILITY_H_
#define ABILITY_H_

#include <string>

#include "ability_parameters.h"

class Ability {
public:
    virtual ~Ability() = default;
    virtual bool Use(const AbilityParameters& ) = 0;

    virtual void Upgrade() = 0;
    virtual int Level() const = 0;

    virtual std::string Code() const = 0;

    virtual int EnergyPerAbility() const { return kBaseEnergyPerAbility; }
    virtual bool CanUse(int energy) const { return energy >= EnergyPerAbility(); }
    virtual int AbilityRadius() const = 0;
private:
    static constexpr int kBaseEnergyPerAbility = 30;
};

#endif