#include "game.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

#include "ability.h"
#include "ability_parameters.h"
#include "cell.h"
#include "distance_attack.h"
#include "field.h"
#include "heal_myself.h"
#include "movement.h"
#include "point.h"
#include "reboot.h"
#include "region_attack.h"
#include "renderer.h"
#include "robot.h"
#include "spawner.h"
#include "status.h"
#include "teleportation.h"

Game::Game(int w, int h) : field_(w, h) {
    CountRobots();
    spawner_.SpawnAll(field_, robots_, player_, enemy_count_, friend_count_, wall_count_);
    UpdateVisibility();
}

Game::~Game() {
    delete player_;
    for (Robot* robot : robots_) delete robot;
}

void Game::Run() {
    UpdateAbilityCommand();

    std::cout << "Move: w, a, s, d\n";
    std::cout << "UA - Use Ability\n";
    std::cout << "end - end of command\n";
    std::cout << "view - mode of view\n";

    Renderer render;
    while (!Win() && !Lose()) {
        render.Draw(field_, player_);
        bool flag_move_ended = false;

        while (!flag_move_ended) {
            std::string command;
            std::cin >> command;

            if (command == "w" || command == "a" || command == "s" || command == "d") {
                flag_move_ended = MoveCommand(command);
            } else if (command == "UA") {
                UseAbilityCommand();
                RemoveDead();
                UpdateVisibility();
                render.Draw(field_, player_);
            } else if (command == "end") {
                flag_move_ended = true;
            } else if (command == "view") {
                std::string mode;
                std::cout << "Choose the render mode: Standart, Enemies, Walls, Statuses\n";
                std::cout << "Type Play to end the visualization\n";
                std::cin >> mode;
                while (mode != "Play") {
                    if (mode != "Standart" && mode != "Enemies" && mode != "Walls" && mode != "Statuses") {
                        std::cout << "Incorrect mode\n";
                    } else {
                        render.Draw(field_, player_, mode);
                    }
                    std::cout << "Choose the render mode: Standart, Enemies, Walls, Statuses\n";
                    std::cout << "Type Play to end the visualization\n";
                    std::cin >> mode;
                }
                render.Draw(field_, player_);
            } else {
                std::cout << "Unknown command\n";
            }
            
            if (LevelUp()) {
                UpdateAbilityCommand();
            }
        }
        movement_.MoveAllRobots(field_, robots_, player_, kRadiusVisibility);
        UpdateAllRobots();
        RemoveDead();
        UpdateVisibility();
    }

    if (Win()) render.DrawWin(field_);
    else render.DrawLose(field_);
}

void Game::CountRobots() {
    int area = field_.Width() * field_.Height();
    enemy_count_ = std::max(1, area / 30);
    friend_count_ = std::max(1, area / 40);
    wall_count_ = std::max(1, area / 30);
}

bool Game::MoveCommand(const std::string& command) {
    if (!movement_.CanRobotMove(player_)) {
        std::cout << "You had a status slowdown\n";
        return false;
    }

    int dx = 0, dy = 0;
    if (command == "w") dy = -1;
    if (command == "s") dy = 1;
    if (command == "a") dx = -1;
    if (command == "d") dx = 1;

    if (movement_.TryMove(field_, player_, dx, dy)) {
        movement_.MovePlayer(field_, player_, dx, dy);
        return true;
    } else {
        std::cout << "Impossible move\n";
        return false;
    }
}

void Game::UseAbilityCommand() {
    if (!movement_.CanRobotUseAbility(player_)) {
        Status* status = player_->GetStatus("REBO");
        Reboot* reboot = dynamic_cast<Reboot*>(status);
        reboot->Finish();
        std::cout << "you had a status reboot\n";
        return;
    }

    std::cout << "Options:\n";
    std::cout << "RA - Radius Attack\n";
    std::cout << "DA - Distance Attack\n";
    std::cout << "HM - Heal Myself\n";
    std::cout << "TP - Teleportation\n";

    std::string code;
    std::cin >> code;
    int dx = -1, dy = -1;
    if (code == "DA" || code == "TP") {
        std::cin >> dx >> dy;
    }

    AbilityParameters parameters;
    parameters.caster = player_;
    parameters.robots = robots_;
    Point start = player_->Position();
    parameters.target = Point(start.X() + dx, start.Y() + dy);

    if (code == "TP") {
        int target_x = parameters.target.X();
        int target_y = parameters.target.Y();
        if (!field_.InBounds(target_x, target_y) ||
            field_.At(target_x, target_y).is_wall ||
            field_.At(target_x, target_y).robot != nullptr) {
            std::cout << "Impossible use\n";
            return;
        }
    } else if (code == "DA") {
        int target_x = parameters.target.X();
        int target_y = parameters.target.Y();
        if (!field_.InBounds(target_x, target_y) ||
            field_.At(target_x, target_y).robot == nullptr) {
            std::cout << "Impossible use\n";
            return;
        }
    }
    
    if (player_->UseAbility(code, parameters)) {
        std::cout << "Ability " << code << " used!\n";

        if (start.X() != player_->Position().X() || start.Y() != player_->Position().Y()) {
            field_.At(start.X(), start.Y()).robot = nullptr;
            field_.SetRobot(player_);
        }
    } else {
        std::cout << "Impossible use\n";
    }
}

bool Game::LevelUp() {
    return player_->TotalAbilityLevel() < player_->Rank();
}

void Game::UpdateAbilityCommand() {
    std::cout << "Choose ability to update\n";
    std::cout << "Options:\n";
    std::cout << "RA - Radius Attack\n";
    std::cout << "DA - Distance Attack\n";
    std::cout << "HM - Heal Myself\n";
    std::cout << "TP - Teleportation\n";

    while (true) {
        std::string code;
        std::cin >> code;
        if (code == "RA" || code == "DA" || code == "HM" || code == "TP") {
            bool flag_had_it = false;
            for (Ability* ability : player_->Abilities()) {
                if (ability->Code() == code) {
                    flag_had_it = true;
                    break;
                }
            }

            if (flag_had_it) {
                player_->UpgradeAbility(code);
                std::cout << "Ability " << code << " upgraded\n";
            } else {
                Ability* new_ability = nullptr;
                if (code == "RA") new_ability = new RegionAttack();
                else if (code == "DA") new_ability = new DistanceAttack();
                else if (code == "HM") new_ability = new HealMyself();
                else if (code == "TP") new_ability = new Teleportation();

                player_->AddAbility(new_ability);
                std::cout << "Ability " << code << " unlocked\n";
            }
            return;
        }
        std::cout << "Incorrect command\n";
    }
}

void Game::UpdateRobot(Robot* robot) {
    robot->EnergyRegen();
    robot->UpdateStatuses();
}

void Game::UpdateAllRobots() {
    UpdateRobot(player_);

    for (Robot* robot : robots_) {
        UpdateRobot(robot);
    }
}

void Game::UpdateVisibility() {
    int width = field_.Width();
    int height = field_.Height();

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Cell& cell = field_.At(x, y);
            Point position = player_->Position();
            bool x_in_radius = std::abs(position.X() - x) <= kRadiusVisibility;
            bool y_in_radius = std::abs(position.Y() - y) <= kRadiusVisibility;

            if (cell.is_visible) {
                if (cell.is_wall) continue;
                if (!x_in_radius || !y_in_radius) cell.is_visible = false;
            } else if (x_in_radius && y_in_radius) {
                cell.is_visible = true;
            }
        }
    }
}

void Game::RemoveDead() {
    for (auto i = robots_.begin(); i != robots_.end(); ) {
        if (!(*i)->IsAlive()) {
            field_.RemoveRobot(*i);
            delete *i;
            i = robots_.erase(i);
        } else {
            ++i;
        }
    }
}

bool Game::Win() const {
    for (Robot* robot : robots_) {
        if (robot->NameIsEnemy() && robot->IsAlive()) return false;
    }
    return player_->IsAlive();
}

bool Game::Lose() const {
    return !player_->IsAlive();
}