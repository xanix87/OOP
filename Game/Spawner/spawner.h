#ifndef SPAWNER_H_
#define SPAWNER_H_

#include <vector>

#include "field.h"
#include "robot.h"

class Spawner {
public:
    Spawner() = default;
    void SpawnAll(Field& field, std::vector<Robot*>& robots, Robot*& player, 
                  int enemy_count, int friend_count, int wall_count);
private:
    Robot* SpawnRobot(Field& field, char name, int health, int damage, int energy);
    void SpawnPlayer(Field& field, Robot*& player);
    void SpawnEnemy(Field& field, std::vector<Robot*>& robots);
    void SpawnFriend(Field& field, std::vector<Robot*>& robots);
    void SpawnWalls(Field& field, int wall_count);
    void SpawnStatuses(Field& field);

    static constexpr int kSlowdownMove = 1;
    static constexpr int kBurnMove = 4;
    static constexpr int kShieldHealth = 40;
};

#endif