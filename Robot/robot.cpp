#include "log.h"
#include "robot.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "ability.h"
#include "ability_parameters.h"
#include "point.h"
#include "shield.h"
#include "burn.h"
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
    return GetStatus(code) != nullptr;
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
    if (health <= 0 || !IsAlive()) return;
    health_ += std::min(health, MaxHealth() - Health());
}

void Robot::TakeDamage(int damage) {
    if (damage <= 0 || !IsAlive()) return;
    Status* status = GetStatus("SHIE");
    if (status) {
        Shield* status_shield = dynamic_cast<Shield*>(status);
        damage = status_shield->NotBlockedDamage(damage);
    }

    int health_update = Health() - damage;
    health_ = std::max(0, health_update);
}

void Robot::ReduceEnergy(int energy) {
    if (energy <= 0 || !IsAlive()) return;
    int energy_update = Energy() - energy;
    energy_ = std::max(0, energy_update);
}

void Robot::EnergyRegen() {
    int energy_update = Energy() + energy_regen_;
    energy_ = std::min(energy_max_, energy_update);
}

void Robot::IncreaseRank() {
    rank_++;
    health_max_ += kHealthPerRank;
    health_regen_ += kHealthRegenPerRank;
    damage_ += kDamagePerRank;
    energy_max_ += kEnergyPerRank;
    energy_regen_ += kEnergyRegenPerRank;
}

bool Robot::RestoreStats(int health, int energy, int rank, int xp) {
    if (rank < rank_ || rank > kMaxRank) return false;
    if (xp < 0 || xp > experience_to_update_) return false;
    if (rank == kMaxRank && xp != experience_to_update_) return false;
    if (rank < kMaxRank && xp == experience_to_update_) return false;

    int levels = rank - rank_;
    if (health < 1 || health > health_max_ + levels * kHealthPerRank) return false;
    if (energy < 0 || energy > energy_max_ + levels * kEnergyPerRank) return false;

    while (rank_ < rank) IncreaseRank();
    health_ = health;
    energy_ = energy;
    experience_ = xp;
    return true;
}

bool Robot::AddExperience(int experience) {
    if (experience <= 0 || Rank() == kMaxRank) return false;

    int experience_update = Experience() + experience;

    if (experience_update < experience_to_update_) {
        experience_ = experience_update;
        return false;
    }

    IncreaseRank();
    Log::Write(Log::GameInfo, std::string(1, name_) + Log::At(Position()) + " rank " + std::to_string(rank_));

    if (Rank() == kMaxRank) {
        experience_ = experience_to_update_;
        return false;
    }

    experience_ = experience_update - experience_to_update_;
    return true;
}

void Robot::InflictDamage(Robot* other, int damage) {
    if (!IsAlive() || !other->IsAlive()) return;
    int before = other->Health();
    other->TakeDamage(damage);
    Log::Write(Log::GameInfo, std::string(1, name_) + Log::At(Position()) + " hit " + other->Name() +
               Log::At(other->Position()) + " damage " + std::to_string(before - other->Health()));
    if (!other->IsAlive() && IsEnemy(other)) {
        AddExperience(kExperiencePerRank * other->Rank());
    }
}

void Robot::Attack(Robot* other) {
    if (CanAttack() && IsAlive() && other->IsAlive()) {
        InflictDamage(other, Damage());
        ReduceEnergy(energy_for_attack_);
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

Ability* Robot::GetAbility(const std::string& code) const {
    for (Ability* ability : abilities_) {
        if (ability->Code() == code) return ability;
    }
    return nullptr;
}

bool Robot::UseAbility(const std::string& code, AbilityParameters& parameters) {
    if (!IsAlive() || parameters.caster != this) return false;
    Ability* ability = GetAbility(code);
    if (!ability || CheckReboot()) return false;

    Point start = Position();
    if (!ability->Use(parameters)) return false;
    Log::Write(Log::GameInfo, std::string(1, name_) + Log::At(start) + " used " + code +
               " target " + Log::At(parameters.target));
    return true;
}

void Robot::AddStatus(Status* status) {
    Status* old_status = GetStatus(status->Code());
    if (old_status) {
        old_status->Merge(status);
        delete status;
    } 
    else {
        statuses_.push_back(status);
    }
}

bool Robot::CheckReboot() {
    for (auto i = statuses_.begin(); i != statuses_.end(); ++i) {
        if ((*i)->Code() == "REBO") {
            delete *i;
            statuses_.erase(i);
            return true;
        }
    }
    return false;
}

void Robot::UpdateStatuses(Robot* player) {
    if (!IsAlive()) return;
    for (auto i = statuses_.begin(); i != statuses_.end(); ) {
        Burn* burn = dynamic_cast<Burn*>(*i);
        bool from_player = burn && burn->FromPlayer();
        (*i)->Update(this);
        if (!IsAlive()) {
            if (from_player && player->IsEnemy(this)) {
                player->AddExperience(kExperiencePerRank * Rank());
            }
            return;
        }
        if ((*i)->IsFinish()) {
            delete *i;
            i = statuses_.erase(i);
        }
        else {
            i++;
        }
    }
}

void Robot::NextLevel(bool keep_status) {
    energy_ = energy_max_;
    if (!keep_status) {
        for (Status* status : statuses_) delete status;
        statuses_.clear();
    }
}

void Robot::SetEnemy(int level, int difficulty) {
    rank_ = std::min(level, kMaxRank);
    int bonus = (difficulty - 2) * 5 + 2 * (level - 1);
    health_max_ = 80 + bonus * 2;
    health_ = health_max_;
    damage_ = 20 + bonus;
    energy_max_ = 100 + (rank_ - 1) * kEnergyPerRank;
    energy_ = energy_max_;
    energy_regen_ = 2 + (rank_ - 1) * kEnergyRegenPerRank;
    if (rank_ == kMaxRank) experience_ = experience_to_update_;
}
