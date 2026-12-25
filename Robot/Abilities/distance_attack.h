#ifndef DISTANCE_ATTACK_H_
#define DISTANCE_ATTACK_H_

#include <string>

#include "base_ability.h"
#include "ability_parameters.h"

class DistanceAttack : public BaseAbility {
public:
    bool Use(const AbilityParameters& parameters) override;
    std::string Code() const override;
    int AbilityRadius() const override;
private:
    static constexpr int kRadiusAttack = 3;
    static constexpr int kDamagePerLevel = 10;
    static constexpr int kBurnMovePerLevel = 2;
};

#endif