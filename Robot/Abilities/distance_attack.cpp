#include "distance_attack.h"

#include <string>

#include "ability.h"
#include "ability_parameters.h"
#include "burn.h"
#include "point.h"
#include "robot.h"

bool DistanceAttack::Use(const AbilityParameters& parameters) {
    if (parameters.caster == nullptr || !parameters.caster->IsAlive()) return false;
    if (!CanUse(parameters.caster->Energy())) return false;

    Point position = parameters.caster->Position();
    int target_x = parameters.target.X();
    int target_y = parameters.target.Y();
    int dist = position.DistanceTo(parameters.target);
    if (dist > kRadiusAttack || dist == 0) return false;


    for (Robot* robot : parameters.robots) {
        bool is_enemy = parameters.caster->IsEnemy(robot);
        if (!is_enemy) continue;

        Point robot_position = robot->Position();
        int robot_x = robot_position.X();
        int robot_y = robot_position.Y();

        if (robot_x == target_x && robot_y == target_y) {
            parameters.caster->ReduceEnergy(EnergyPerAbility());
            int damage = parameters.caster->Damage() + kDamagePerLevel * (level_ - 1);
            robot->TakeDamage(damage);
            if (robot->IsAlive()) {
                robot->AddStatus(new Burn(kBurnMovePerLevel * level_));
            }
            return true;
        }
    }
    return false;
}

void DistanceAttack::Upgrade() {
    level_++;
}

int DistanceAttack::Level() const {
    return level_;
}

std::string DistanceAttack::Code() const {
    return "DA";
}

int DistanceAttack::AbilityRadius() const {
    return kRadiusAttack;
}
