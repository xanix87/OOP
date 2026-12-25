#ifndef HEAL_MYSELF_H_
#define HEAL_MYSELF_H_

#include <string>

#include "base_ability.h"
#include "ability_parameters.h"

class HealMyself : public BaseAbility {
public:
    bool Use(const AbilityParameters& parameters) override;
    std::string Code() const override;
    int AbilityRadius() const override;
private:
    static constexpr int kHealAmount = 20;
    static constexpr int kHealPerLevel = 10;
};

#endif