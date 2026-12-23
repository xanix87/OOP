#include "spawner.h"

#include <vector>

#include "ability.h"
#include "ability_parameters.h"
#include "burn.h"
#include "cell.h"
#include "field.h"
#include "heal_myself.h"
#include "point.h"
#include "reboot.h"
#include "robot.h"
#include "shield.h"
#include "slowdown.h"
#include "status.h"
#include "teleportation.h"


void Spawner::SpawnAll(Field& field, std::vector<Robot*>& robots, Robot*& player, 
                       int enemy_count, int friend_count, int wall_count) {
    SpawnPlayer(field, player);

    for (int i = 0; i < enemy_count; i++) {
        SpawnEnemy(field, robots);
    }

    for (int i = 0; i < friend_count; i++) {
        SpawnFriend(field, robots);
    }

    SpawnWalls(field, wall_count);

    SpawnStatuses(field);
}

Robot* Spawner::SpawnRobot(Field& field, char name, int health, int damage, int energy) {
    Point position = field.RandomEmptyPosition();    
    Robot* robot = new Robot(name, position.X(), position.Y(), health, damage, energy);
    field.SetRobot(robot);
    
    return robot;
}

void Spawner::SpawnPlayer(Field& field, Robot*& player) {
    player = SpawnRobot(field, 'P', 100, 30, 100);
}

void Spawner::SpawnEnemy(Field& field, std::vector<Robot*>& robots) {
    Robot* robot = SpawnRobot(field, 'E', 80, 20, 100);

    if (std::rand() % 2 == 0) robot->AddAbility(new HealMyself());
    else robot->AddAbility(new Teleportation());

    robots.push_back(robot);
}

void Spawner::SpawnFriend(Field& field, std::vector<Robot*>& robots) {
    Robot* robot = SpawnRobot(field, 'F', 80, 20, 100);
    robots.push_back(robot);
}

void Spawner::SpawnWalls(Field& field, int wall_count) {
    field.GenerateWalls(wall_count);
}

void Spawner::SpawnStatuses(Field& field) {
    for (int y = 0; y < field.Height(); y++) {
        for (int x = 0; x < field.Width(); x++) {
            Cell& cell = field.At(x, y);
            if (cell.is_wall || cell.robot) continue;

            int chance = std::rand() % 100;
            int count_status = 0;
            if (chance < 2) count_status = 2;
            else if (chance < 5) count_status = 1;

            std::vector<int> not_used_status = {0, 1, 2, 3};
            
            for (int i = 0; i < count_status; i++) {
                int random_index = std::rand() % not_used_status.size();
                int status_index = not_used_status[random_index];
                not_used_status.erase(not_used_status.begin() + random_index);

                Status* new_status = nullptr;
                switch (status_index) {
                    case 0:
                        new_status = new Slowdown(kSlowdownMove);
                        break;
                    case 1:
                        new_status = new Burn(kBurnMove);
                        break;
                    case 2:
                        new_status = new Reboot();
                        break;
                    case 3:
                        new_status = new Shield(kShieldHealth);
                        break;
                }

                cell.statuses.push_back(new_status);
            }
        }
    }
}