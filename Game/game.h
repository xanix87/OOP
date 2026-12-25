#ifndef GAME_H_
#define GAME_H_

#include "actions.h"

class Menu;

template<class Levels>
class Game {
public:
    bool Start(std::unique_ptr<GameState>& state, int w, int h, Difficulty difficulty);
    Command Run(std::unique_ptr<GameState>& state, Menu& menu);

private:
    bool NextLevel(std::unique_ptr<GameState>& state);
    Levels levels_;
    Actions actions_;
};

#endif
