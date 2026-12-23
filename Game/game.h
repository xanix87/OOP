#ifndef GAME_H_
#define GAME_H_

#include <string>
#include <vector>

#include "field.h"
#include "movement.h"
#include "robot.h"
#include "spawner.h"

class Game {
public:
    Game(int w, int h);
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    void Run();
private:
    void CountRobots();

    bool MoveCommand(const std::string& command);
    void UseAbilityCommand();
    bool LevelUp();
    void UpdateAbilityCommand();

    void UpdateRobot(Robot* robot);
    void UpdateAllRobots();
    void UpdateVisibility();
    void RemoveDead();

    bool Win() const;
    bool Lose() const;

    static constexpr int kRadiusVisibility = 5;

    Field field_;
    Robot* player_ = nullptr;
    std::vector<Robot*> robots_;
    Spawner spawner_;
    Movement movement_;
    int enemy_count_;
    int friend_count_;
    int wall_count_;
};

#endif