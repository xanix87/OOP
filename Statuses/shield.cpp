#include "shield.h"

#include <string>

#include "status.h"

Shield::Shield(int health) : shield_health_(health)
{}

void Shield::Merge(Status* other) {
    Shield* other_shield = dynamic_cast<Shield*>(other);
    if (other_shield) {
        shield_health_ += other_shield->ShieldHealth();
    }
}

bool Shield::IsFinish() const {
    return ShieldHealth() <= 0;
}

int Shield::ShieldHealth() const {
    return shield_health_;
}

int Shield::NotBlockedDamage(int damage) {
    if (ShieldHealth() >= damage) {
        shield_health_ -= damage;
        return 0;
    }
    int will_take_damage = damage - shield_health_;
    shield_health_ = 0;
    return will_take_damage;
}

std::string Shield::Code() const {
    return "SHIE";
}

Status* Shield::Clone() const {
    return new Shield(*this);
}
