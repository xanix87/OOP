#ifndef BASE_ABILITY_H_
#define BASE_ABILITY_H_

#include "ability.h"

class BaseAbility : public Ability {
public:
    void Upgrade() override;
    int Level() const override;
    int EnergyPerAbility() const override;
    bool CanUse(int energy) const override;
protected:
    static constexpr int kBaseEnergyPerAbility = 30;
private:
    int level_ = 1;
};

#endif
