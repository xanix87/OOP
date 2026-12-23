#include "robot.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "ability.h"
#include "ability_parameters.h"
#include "point.h"
#include "shield.h"
#include "status.h"

Robot::Robot(char name, int x, int y, int health, int damage, int energy)
    : name_(name),
      position_(x, y),
      health_(health), health_max_(health), health_regen_(health / 10),
      damage_(damage),
      energy_(energy), energy_max_(energy), energy_regen_(energy / 50), energy_for_attack_(energy / 10),
      experience_(0), experience_to_update_(100),
      rank_(1) {
    if (health <= 10 || damage <= 5 || energy <= 10 || (name != 'P' && name != 'F' && name != 'E')) {
        throw std::invalid_argument("Robot: bad parameters");
    }
}

Robot::~Robot() {
    for (Ability* ability : abilities_) {
        delete ability;
    }
    for (Status* status : statuses_) {
        delete status;
    }
}

char Robot::Name() const {
    return name_;
}

Point Robot::Position() const {
    return position_;
}

int Robot::Health() const {
    return health_;
}

int Robot::MaxHealth() const {
    return health_max_;
}

int Robot::Damage() const {
    return damage_;
}

int Robot::Energy() const {
    return energy_;
}

int Robot::Experience() const {
    return experience_;
}

int Robot::Rank() const {
    return rank_;
}

const std::vector<Ability*>& Robot::Abilities() const {
    return abilities_;
}

const std::vector<Status*>& Robot::Statuses() const {
    return statuses_;
}

bool Robot::NameIsEnemy() const {
    return Name() == 'E';
}

bool Robot::IsTeammate(Robot* other) const {
    bool me_is_enemy = NameIsEnemy();
    bool other_is_enemy = other->NameIsEnemy();
    return me_is_enemy == other_is_enemy;
}

bool Robot::IsEnemy(Robot* other) const {
    bool me_is_enemy = NameIsEnemy();
    bool other_is_enemy = other->NameIsEnemy();
    return me_is_enemy != other_is_enemy;
}

bool Robot::IsAlive() const {
    return Health() > 0;
}

bool Robot::CanAttack() const {
    return Energy() >= energy_for_attack_;
}

int Robot::TotalAbilityLevel() const {
    int total = 0;
    for (Ability* ability : abilities_) {
        total += ability->Level();
    }
    return total;
}

bool Robot::HasStatus(const std::string& code) const {
    for (Status* status : statuses_) {
        if (status->Code() == code) {
            return true;
        }
    }
    return false;
}

Status* Robot::GetStatus(const std::string& code) const {
    for (Status* status : statuses_) {
        if (status->Code() == code) {
            return status;
        }
    }
    return nullptr;
}

void Robot::HealthRegen(int health) {
    int health_update = Health() + health;
    health_ = std::min(health_max_, health_update);
}

void Robot::TakeDamage(int damage) {
    Status* status = GetStatus("SHIE");
    if (status) {
        Shield* status_shield = dynamic_cast<Shield*>(status);
        damage = status_shield->NotBlockedDamage(damage);
    }

    int health_update = Health() - damage;
    health_ = std::max(0, health_update);
}

void Robot::ReduceEnergy(int energy) {
    int energy_update = Energy() - energy;
    energy_ = std::max(0, energy_update);
}

void Robot::EnergyRegen() {
    int energy_update = Energy() + energy_regen_;
    energy_ = std::min(energy_max_, energy_update);
}

bool Robot::AddExperience(int experience) {
    if (Rank() == kMaxRank) return false;

    int experience_update = Experience() + experience;

    if (experience_update < experience_to_update_) {
        experience_ = experience_update;
        return false;
    }

    rank_++;
    health_max_ += kHealthPerRank;
    health_regen_ += kHealthRegenPerRank;
    damage_ += kDamagePerRank;
    energy_max_ += kEnergyPerRank;
    energy_regen_ += kEnergyRegenPerRank;

    if (Rank() == kMaxRank) {
        experience_ = experience_to_update_;
        return false;
    }

    experience_ = experience_update - experience_to_update_;
    return true;
}

void Robot::Attack(Robot* other) {
    if (CanAttack()) {
        other->TakeDamage(Damage());
        ReduceEnergy(energy_for_attack_);

        if (!other->IsAlive()) {
            AddExperience(kExperiencePerRank * other->Rank());
        }
    }
}

void Robot::TakeRegenFrom(Robot* other) {
    HealthRegen(other->health_regen_);
}

void Robot::Interplay(Robot* other) {
    if (IsTeammate(other)) {
        TakeRegenFrom(other);
    }
    else {
        Attack(other);
    }
}

void Robot::ChangePosition(int new_x, int new_y) {
    position_.ChangeCoordinates(new_x, new_y);
}

void Robot::AddAbility(Ability* ability) {
    abilities_.push_back(ability);
}

void Robot::UpgradeAbility(const std::string& code) {
    for (Ability* ability : abilities_) {
        if (ability->Code() == code) {
            ability->Upgrade();
            return;
        }
    }
}

bool Robot::UseAbility(const std::string& code, AbilityParameters& parameters) {
    for (Ability* ability : abilities_) {
        if (ability->Code() == code) {
            return ability->Use(parameters);
        }
    }
    return false;
}

void Robot::AddStatus(Status* status) {
    const std::string code = status->Code();
    if (HasStatus(code)) {
        Status* old_status = GetStatus(code);
        old_status->Merge(status);
        delete status;
    } 
    else {
        statuses_.push_back(status);
        status->Apply(this);
    }
}

void Robot::UpdateStatuses() {
    for (auto i = statuses_.begin(); i != statuses_.end(); ) {
        (*i)->Update(this);
        if ((*i)->IsFinish()) {
            delete *i;
            i = statuses_.erase(i);
        }
        else {
            i++;
        }
    }
}
