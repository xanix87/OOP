#ifndef ROBOT_H_
#define ROBOT_H_

#include <string>
#include <vector>

#include "ability.h"
#include "ability_parameters.h"
#include "point.h"
#include "status.h"

class Robot {
public:
    Robot(char name, int x, int y, int health, int damage, int energy);
    ~Robot();
    Robot(const Robot&) = delete;
    Robot& operator=(const Robot&) = delete;

    char Name() const;
    Point Position() const;
    int Health() const;
    int MaxHealth() const;
    int Damage() const;
    int Energy() const;
    int Experience() const;
    int Rank() const;
    const std::vector<Ability*>& Abilities() const;
    const std::vector<Status*>& Statuses() const;

    bool NameIsEnemy() const;
    bool IsTeammate(Robot* other) const;
    bool IsEnemy(Robot* other) const;
    bool IsAlive() const;
    bool CanAttack() const;
    int TotalAbilityLevel() const;
    bool HasStatus(const std::string& code) const;
    Status* GetStatus(const std::string& code) const;

    void HealthRegen(int health);
    void TakeDamage(int damage);
    void ReduceEnergy(int energy);
    void EnergyRegen();
    bool AddExperience(int experience);
    void InflictDamage(Robot* other, int damage);
    void Attack(Robot* other);
    void TakeRegenFrom(Robot* other);
    void Interplay(Robot* other);
    void ChangePosition(int new_x, int new_y);
    void AddAbility(Ability* ability);
    Ability* GetAbility(const std::string& code) const;
    bool RestoreStats(int health, int energy, int rank, int xp);
    bool UseAbility(const std::string& code, AbilityParameters& parameters);
    void AddStatus(Status* status);
    void UpdateStatuses(Robot* player);
    bool CheckReboot();
    void NextLevel(bool keep_status);
    void SetEnemy(int level, int difficulty);
private:
    void IncreaseRank();
    static constexpr int kExperiencePerRank = 10;
    static constexpr int kHealthPerRank = 10;
    static constexpr int kHealthRegenPerRank = 5;    
    static constexpr int kDamagePerRank = 10;
    static constexpr int kEnergyPerRank = 10;
    static constexpr int kEnergyRegenPerRank = 10;
    static constexpr int kMaxRank = 10;
    
    char name_;

    Point position_;

    int health_;
    int health_max_;
    int health_regen_;

    int damage_;

    int energy_;
    int energy_max_;
    int energy_regen_;
    int energy_for_attack_;

    int experience_;
    int experience_to_update_;

    int rank_;

    std::vector<Ability*> abilities_;
    std::vector<Status*> statuses_;
};

#endif