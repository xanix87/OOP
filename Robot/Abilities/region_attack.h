#ifndef REGION_ATTACK_H_
#define REGION_ATTACK_H_

#include <string>

#include "base_ability.h"
#include "ability_parameters.h"

class RegionAttack : public BaseAbility {
public:
    bool Use(const AbilityParameters& parameters) override;
    std::string Code() const override;
    int AbilityRadius() const override;
};

#endif