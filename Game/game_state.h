#ifndef GAME_STATE_H_
#define GAME_STATE_H_

#include <memory>
#include "field.h"
#include "difficulty.h"
#include "command.h"

struct GameState {
    GameState(int w, int h);
    ~GameState();
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    Field field;
    Robot* player = nullptr;
    std::vector<Robot*> robots;
    Difficulty difficulty;
    int mode = 1;
    int level = 1;
    int turn = 1;
    bool used = false;
    bool ability_menu = false;
    int view = 0;
    std::string target;
    Point cursor{0, 0};

    bool InSight(int x, int y) const;
    void UpdateVisibility();
    Robot* AddRobot(char name, int x, int y);
    void RemoveDead();
    bool Won() const;
    bool NeedAbility() const;
    bool CanUse() const;
    void StartTurn();
    static Ability* NewAbility(const std::string& code);
    static Status* NewStatus(int index, bool from_cell = true);
    static constexpr int kRadiusVisibility = 5;
};

#endif
