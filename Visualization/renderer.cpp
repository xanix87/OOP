#include "renderer.h"

#include <iostream>
#include "custom_view.h"

template<class View>
std::string Renderer<View>::DrawCell(const Cell& cell, int mode) const {
    if (mode == 4 && !cell.statuses.empty()) {
        std::string second;
        if (cell.statuses.size() == 2) second = cell.statuses[1]->Code();
        return view_.StatusText(cell.statuses[0]->Code(), second);
    }
    bool show_enemy = mode == 2 && cell.robot && cell.robot->NameIsEnemy();
    bool show_wall = mode == 3 && cell.is_wall;
    if (!cell.is_visible && mode != 4 && !show_enemy && !show_wall) return " ";
    if (cell.robot) return view_.CellText(mode, std::string(1, cell.robot->Name()));
    if (cell.is_wall) return view_.CellText(mode, "#");
    return view_.CellText(mode, ".");
}

template<class View>
void Renderer<View>::DrawStatusColors() const {
    std::cout << "Cell statuses:\n";
    std::cout << view_.StatusText("BURN") << " Burn    ";
    std::cout << view_.StatusText("SLOW") << " Slowdown    ";
    std::cout << view_.StatusText("REBO") << " Overload    ";
    std::cout << view_.StatusText("SHIE") << " Shield\n";
    std::cout << "Background - first status\nColor of s - second status\n\n";
}

template<class View>
void Renderer<View>::DrawStats(const GameState& state) const {
    const Robot& player = *state.player;
    std::cout << "Health: " << player.Health() << "/" << player.MaxHealth()
              << "   Energy: " << player.Energy() << "   Damage: " << player.Damage()
              << "   Rank: " << player.Rank() << "   XP: " << player.Experience() << "\nAbilities:";
    for (Ability* ability : player.Abilities()) {
        std::cout << " " << ability->Code() << " Lv." << ability->Level()
                  << " (" << ability->EnergyPerAbility() << ")";
    }
    std::cout << "\nStatuses:";
    if (player.Statuses().empty()) std::cout << " None";
    for (Status* status : player.Statuses()) std::cout << " " << status->Code();
    std::cout << '\n';
}

template<class View>
char Renderer<View>::Key(const std::string& keys, Command command) const {
    return keys[static_cast<int>(command)];
}

template<class View>
void Renderer<View>::DrawKeys(const GameState& state, const std::string& keys) const {
    bool need_ability = state.NeedAbility();
    if (!state.target.empty() && !state.view) {
        std::cout << keys.substr(0, 4) << " Aim " << state.target << " (+)  "
                  << Key(keys, Command::Confirm) << " Confirm  dx dy: "
                  << state.cursor.X() - state.player->Position().X() << " "
                  << state.cursor.Y() - state.player->Position().Y() << '\n';
    } else if (state.view) {
        std::cout << Key(keys, Command::Normal) << " Normal  " << Key(keys, Command::Enemies) << " Enemies  "
                  << Key(keys, Command::Walls) << " Walls  " << Key(keys, Command::Statuses) << " Statuses\n";
    } else if (need_ability || state.ability_menu) {
        if (need_ability) {
            if (state.difficulty.no_upgrade || state.player->Abilities().empty()) std::cout << "Choose a new ability\n";
            else std::cout << "Choose or upgrade ability\n";
        }
        if (state.target.empty()) {
            std::cout << Key(keys, Command::Area) << " RA Area  " << Key(keys, Command::Range) << " DA Range  "
                      << Key(keys, Command::Heal) << " HM Heal  " << Key(keys, Command::Jump) << " TP Jump\n";
        }
    } else {
        std::cout << keys.substr(0, 4) << " Move   " << Key(keys, Command::Ability)
                  << " Use ability   " << Key(keys, Command::Wait) << " End turn\n";
    }
    if (!need_ability) std::cout << Key(keys, Command::View) << " View   " << Key(keys, Command::Back) << " Back   ";
    std::cout << Key(keys, Command::Save) << " Save   " << Key(keys, Command::Load)
              << " Load   " << Key(keys, Command::Menu) << " Menu\n";
}

template<class View>
void Renderer<View>::Draw(const GameState& state, const std::string& keys, const std::string& message) const {
    const char* modes[] = {"", "Fixed", "Random", "Infinite levels"};
    const char* difficulties[] = {"", "Easy", "Normal", "Hard"};
    const Difficulty& rules = state.difficulty;
    std::cout << "\033[2J\033[H" << modes[state.mode] << "   Level " << state.level
              << "   Turn " << state.turn << "   " << difficulties[rules.level];
    if (rules.one_ability) std::cout << " | One ability";
    if (rules.random_status) std::cout << " | Random status";
    if (rules.keep_status) std::cout << " | Keep statuses";
    if (rules.no_upgrade) std::cout << " | No upgrades";
    std::cout << '\n';
    const Field& field = state.field;
    int mode = std::max(1, state.view);
    std::string border = "%" + std::string(field.Width() * 2, '-') + "%\n";
    std::cout << border;
    for (int y = 0; y < field.Height(); y++) {
        std::cout << "| ";
        for (int x = 0; x < field.Width(); x++) {
            if (!state.view && !state.target.empty() && state.cursor.X() == x && state.cursor.Y() == y)
                std::cout << "\033[7m+\033[0m";
            else std::cout << DrawCell(field.At(x, y), mode);
            std::cout << " ";
        }
        std::cout << "|\n";
    }
    std::cout << border;
    if (mode == 4) DrawStatusColors();
    DrawStats(state);
    DrawKeys(state, keys);
    std::cout << message << '\n' << std::flush;
}

template<class View>
bool Renderer<View>::Load() {
    return view_.Load();
}

template class Renderer<DefaultView>;
template class Renderer<CustomView>;
