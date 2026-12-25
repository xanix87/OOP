#ifndef SHIELD_H_
#define SHIELD_H_

#include <string>

#include "status.h"

class Shield : public Status {
public:
    Status* Clone() const override;
    Shield(int health);
    void Merge(Status* other) override;
    bool IsFinish() const override;
    int ShieldHealth() const;
    int NotBlockedDamage(int damage);
    std::string Code() const override;
private:
    int shield_health_;
};

#endif