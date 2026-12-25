#include "region_attack.h"

#include <string>

#include "ability.h"
#include "ability_parameters.h"
#include "point.h"
#include "reboot.h"
#include "robot.h"

bool RegionAttack::Use(const AbilityParameters& parameters) {
    if (parameters.caster == nullptr || !parameters.caster->IsAlive()) return false;
    if (!CanUse(parameters.caster->Energy())) return false;

    parameters.caster->ReduceEnergy(EnergyPerAbility());

    Point caster_position = parameters.caster->Position();
    int radius = Level();

    for (Robot* robot : parameters.robots) {
        if (!robot->IsAlive()) continue;

        Point position = robot->Position();
        int dist = caster_position.DistanceTo(position);
        if (dist > radius || dist == 0) continue;
        
        parameters.caster->InflictDamage(robot, parameters.caster->Damage());
        if (robot->IsAlive()) {
            robot->AddStatus(new Reboot());
        }
    }
    return true;
}

std::string RegionAttack::Code() const {
    return "RA";
}

int RegionAttack::AbilityRadius() const {
    return Level();
}