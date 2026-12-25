#include "game_state.h"
#include "random_number.h"
#include "burn.h"
#include "slowdown.h"
#include "shield.h"
#include "reboot.h"
#include "distance_attack.h"
#include "region_attack.h"
#include "heal_myself.h"
#include "teleportation.h"
#include "log.h"

GameState::GameState(int w, int h) : field(w, h) {}

GameState::~GameState() {
    delete player;
    for (Robot* robot : robots) delete robot;
}

Robot* GameState::AddRobot(char name, int x, int y) {
    if (!field.InBounds(x, y)) return nullptr;
    Cell& cell = field.At(x, y);
    if (cell.is_wall || cell.robot) return nullptr;

    if (name == 'P') {
        if (player) return nullptr;
        player = new Robot('P', x, y, 100, 30, 100);
        field.SetRobot(player);
        return player;
    }

    if (name != 'E' && name != 'F') return nullptr;
    Robot* robot = new Robot(name, x, y, 80, 20, 100);
    if (name == 'E') robot->SetEnemy(level, difficulty.level);
    robots.push_back(robot);
    field.SetRobot(robot);
    return robot;
}

Ability* GameState::NewAbility(const std::string& code) {
    if (code == "RA") return new RegionAttack();
    if (code == "DA") return new DistanceAttack();
    if (code == "HM") return new HealMyself();
    if (code == "TP") return new Teleportation();
    return nullptr;
}

Status* GameState::NewStatus(int index, bool from_cell) {
    if (index == 0) return new Slowdown(1, from_cell);
    if (index == 1) return new Burn(4);
    if (index == 2) return new Reboot();
    return new Shield(40);
}

void GameState::StartTurn() {
    used = false;
    if (difficulty.random_status) {
        Status* status = NewStatus(RandomNumber::engine() % 4, false);
        Log::Write(Log::GameInfo, "Player gets " + status->Code());
        player->AddStatus(status);
    }
}

bool GameState::NeedAbility() const {
    if (difficulty.no_upgrade && player->Abilities().size() == 4) return false;
    return player->TotalAbilityLevel() < player->Rank();
}

bool GameState::CanUse() const {
    if (difficulty.one_ability && used) return false;
    for (Ability* ability : player->Abilities()) {
        if (ability->CanUse(player->Energy())) return true;
    }
    return false;
}

bool GameState::InSight(int x, int y) const {
    Point position = player->Position();
    return std::abs(position.X() - x) <= kRadiusVisibility &&
           std::abs(position.Y() - y) <= kRadiusVisibility;
}

void GameState::UpdateVisibility() {
    for (int y = 0; y < field.Height(); y++) {
        for (int x = 0; x < field.Width(); x++) {
            Cell& cell = field.At(x, y);
            if (cell.is_wall && cell.is_visible) continue;
            cell.is_visible = InSight(x, y);
        }
    }
}

void GameState::RemoveDead() {
    for (auto i = robots.begin(); i != robots.end();) {
        if (!(*i)->IsAlive()) {
            Log::Write(Log::GameInfo, std::string(1, (*i)->Name()) + " died at " + Log::At((*i)->Position()));
            field.RemoveRobot(*i);
            delete *i;
            i = robots.erase(i);
        } else ++i;
    }
}

bool GameState::Won() const {
    if (!player->IsAlive()) return false;
    for (Robot* robot : robots) {
        if (robot->NameIsEnemy()) return false;
    }
    return true;
}
