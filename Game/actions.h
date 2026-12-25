#ifndef ACTIONS_H_
#define ACTIONS_H_

#include "game_state.h"
#include "movement.h"

class Actions {
public:
    std::string Play(GameState& state, Command command);
private:
    Movement movement_;
    std::string Use(GameState& state, std::string code);
    std::string Upgrade(GameState& state, const std::string& code);
    std::string Move(GameState& state, int dx, int dy);
    std::string Aim(GameState& state, int dx, int dy);
    void EndTurn(GameState& state);
};

#endif
