#include "actions.h"

#include "log.h"

std::string Actions::Upgrade(GameState& state, const std::string& code) {
    if (code.empty()) return "Choose an ability";
    Robot* player = state.player;
    Ability* ability = player->GetAbility(code);
    if (ability) {
        if (state.difficulty.no_upgrade) return "Choose a new ability";
        ability->Upgrade();
        Log::Write(Log::GameInfo, "Upgrade " + code);
        return "";
    }
    player->AddAbility(GameState::NewAbility(code));
    Log::Write(Log::GameInfo, "Learn " + code);
    return "";
}

std::string Actions::Use(GameState& state, std::string code) {
    Robot* player = state.player;
    if (state.used && state.difficulty.one_ability) return "One ability per turn";
    Ability* chosen = player->GetAbility(code);
    if (!chosen) return "You do not have this ability";
    if (player->CheckReboot()) return "Overload. Try again";
    if (!chosen->CanUse(player->Energy())) return "Not enough energy";

    Point start = player->Position();
    AbilityParameters parameters;
    parameters.caster = player;
    parameters.robots = state.robots;
    parameters.target = start;
    if (code == "DA" || code == "TP") {
        if (state.target.empty()) {
            state.target = code;
            state.cursor = start;
            return "";
        }
        parameters.target = state.cursor;
        int distance = start.DistanceTo(state.cursor);
        if (!distance || distance > chosen->AbilityRadius()) return "Target out of range";
        Cell& cell = state.field.At(state.cursor.X(), state.cursor.Y());
        if (code == "TP" && (cell.is_wall || cell.robot)) return "Cell is not free";
        if (code == "DA" && (!cell.robot || !player->IsEnemy(cell.robot))) return "No enemy here";
    }
    if (!player->UseAbility(code, parameters)) return "Cannot use ability";
    if (code == "TP") {
        state.field.At(start.X(), start.Y()).robot = nullptr;
        state.field.SetRobot(player);
        state.field.At(state.cursor.X(), state.cursor.Y()).ApplyStatuses();
    }
    state.used = true;
    state.target.clear();
    state.RemoveDead();
    state.UpdateVisibility();
    state.ability_menu = state.CanUse();
    return "";
}

void Actions::EndTurn(GameState& state) {
    state.RemoveDead();
    if (state.Won()) return;
    movement_.MoveAllRobots(state.field, state.robots, state.player, state.kRadiusVisibility);
    state.RemoveDead();
    state.player->EnergyRegen();
    state.player->UpdateStatuses(state.player);
    for (Robot* robot : state.robots) {
        robot->EnergyRegen();
        robot->UpdateStatuses(state.player);
    }
    state.RemoveDead();
    state.UpdateVisibility();
    state.turn++;
    if (state.player->IsAlive() && !state.Won()) state.StartTurn();
    Log::Write(Log::GameInfo, "Turn " + std::to_string(state.turn));
}

std::string Actions::Play(GameState& state, Command command) {
    std::string code;
    if (command == Command::Area) code = "RA";
    if (command == Command::Range) code = "DA";
    if (command == Command::Heal) code = "HM";
    if (command == Command::Jump) code = "TP";
    if (state.NeedAbility()) return Upgrade(state, code);

    if (command == Command::Back) {
        if (state.view) state.view = 0;
        else if (!state.target.empty()) state.target.clear();
        else state.ability_menu = false;
        return "";
    }
    if (command == Command::View) {
        if (state.view == 0) state.view = 1;
        else state.view = 0;
        return "";
    }
    if (state.view) {
        if (command == Command::Normal) state.view = 1;
        else if (command == Command::Enemies) state.view = 2;
        else if (command == Command::Walls) state.view = 3;
        else if (command == Command::Statuses) state.view = 4;
        else return "Choose a view";
        return "";
    }

    int dx = 0, dy = 0;
    if (command == Command::Up) dy = -1;
    if (command == Command::Down) dy = 1;
    if (command == Command::Left) dx = -1;
    if (command == Command::Right) dx = 1;

    if (!state.target.empty()) {
        if (command == Command::Confirm) return Use(state, state.target);
        return Aim(state, dx, dy);
    }
    if (!code.empty()) return Use(state, code);
    if (command == Command::Ability) {
        if (!state.CanUse()) return "No ability available";
        state.ability_menu = true;
        return "";
    }
    if (state.ability_menu) return "Choose an ability or go back";
    if (command == Command::Wait) {
        Log::Write(Log::GameInfo, "Player waits");
        EndTurn(state);
        return "";
    }
    if (dx || dy) return Move(state, dx, dy);
    return "Unknown command";
}

std::string Actions::Aim(GameState& state, int dx, int dy) {
    if (!dx && !dy) return "Move the target or go back";
    int x = state.cursor.X() + dx, y = state.cursor.Y() + dy;
    if (!state.field.InBounds(x, y)) return "Outside the field";
    state.cursor = Point(x, y);
    return "";
}

std::string Actions::Move(GameState& state, int dx, int dy) {
    if (!movement_.CanRobotMove(state.player)) return "Slowdown";
    if (!movement_.TryMove(state.field, state.player, dx, dy)) return "Wall or field edge";
    Point start = state.player->Position();
    Robot* other = state.field.At(start.X() + dx, start.Y() + dy).robot;
    if (other && state.player->IsEnemy(other) && !state.player->CanAttack()) return "Not enough energy";
    movement_.MovePlayer(state.field, state.player, dx, dy);
    EndTurn(state);
    return "";
}
