#ifndef REGION_ATTACK_H_
#define REGION_ATTACK_H_

#include <string>

#include "ability.h"
#include "ability_parameters.h"

class RegionAttack : public Ability {
public:
    bool Use(const AbilityParameters& parameters) override;
    void Upgrade() override;
    int Level() const override;
    std::string Code() const override;
    int AbilityRadius() const override;
private:
    int level_ = 1;
};

#endif