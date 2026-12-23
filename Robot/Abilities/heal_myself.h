#ifndef HEAL_MYSELF_H_
#define HEAL_MYSELF_H_

#include <string>

#include "ability.h"
#include "ability_parameters.h"

class HealMyself : public Ability {
public:
    bool Use(const AbilityParameters& parameters) override;
    void Upgrade() override;
    int Level() const override;
    std::string Code() const override;
    int AbilityRadius() const override;
private:
    static constexpr int kHealAmount = 20;
    static constexpr int kHealPerLevel = 10;
    int level_ = 1;
};

#endif