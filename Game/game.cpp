#include "game.h"
#include "fixed_levels.h"
#include "random_levels.h"
#include "infinite_levels.h"

#include "menu.h"
#include "log.h"

template<class Levels>
bool Game<Levels>::Start(std::unique_ptr<GameState>& state, int w, int h, Difficulty difficulty) {
    state = levels_.Create(w, h, 1, difficulty);
    if (!state) return false;
    state->StartTurn();
    state->UpdateVisibility();
    Log::Write(Log::ProgramInfo, "New game, mode " + std::to_string(state->mode));
    return true;
}

template<class Levels>
Command Game<Levels>::Run(std::unique_ptr<GameState>& state, Menu& menu) {
    std::string message;
    while (true) {
        Command command = menu.Next(*state, message);
        if (command == Command::Menu || command == Command::Save || command == Command::Load)
            return command;
        message = actions_.Play(*state, command);
        if (!message.empty()) Log::Write(Log::GameError, message);

        if (!state->player->IsAlive()) {
            message = "Defeat";
            break;
        }
        if (!state->Won() || state->NeedAbility()) continue;
        if (Levels::kCount > 0 && state->level == Levels::kCount) {
            message = "Victory";
            break;
        }
        if (!NextLevel(state)) {
            Log::Write(Log::ProgramError, "Level error");
            menu.Finish("Level error");
            return Command::Menu;
        }
        message.clear();
    }
    Log::Write(Log::GameInfo, message);
    menu.Finish(message);
    return Command::Menu;
}

template<class Levels>
bool Game<Levels>::NextLevel(std::unique_ptr<GameState>& state) {
    int w = state->field.Width();
    int h = state->field.Height();
    std::unique_ptr<GameState> next = levels_.Create(w, h, state->level + 1, state->difficulty);
    if (!next) return false;

    Point start = next->player->Position();
    delete next->player;
    next->player = state->player;
    state->player = nullptr;
    next->player->ChangePosition(start.X(), start.Y());
    next->field.SetRobot(next->player);
    next->player->NextLevel(next->difficulty.keep_status);
    next->StartTurn();
    next->UpdateVisibility();
    state = std::move(next);
    Log::Write(Log::GameInfo, "Level " + std::to_string(state->level));
    return true;
}

template class Game<FixedLevels>;
template class Game<RandomLevels<5>>;
template class Game<InfiniteLevels>;
