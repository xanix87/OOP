#include "fixed_levels.h"

#include <fstream>
#include "spawner.h"

std::unique_ptr<GameState> FixedLevels::Create(int w, int h, int level, Difficulty difficulty) {
    std::ifstream file("Levels/level" + std::to_string(level) + ".txt");
    if (!(file >> w >> h) || w < 6 || h < 6 || w > 99 || h > 99) return nullptr;
    std::unique_ptr<GameState> state = std::make_unique<GameState>(w, h);
    state->level = level;
    state->difficulty = difficulty;
    int walls = 0;
    std::string row;
    for (int y = 0; y < h; y++) {
        if (!(file >> row) || int(row.size()) != w) return nullptr;
        for (int x = 0; x < w; x++) {
            Cell& cell = state->field.At(x, y);
            char name = row[x];
            if (name == '.') continue;
            if (name == '#') {
                cell.is_wall = true;
                walls++;
            } else if (name >= '1' && name <= '4') {
                cell.statuses.push_back(GameState::NewStatus(name - '1'));
            } else if (name == 'E' || name == 'T') {
                Robot* enemy = state->AddRobot('E', x, y);
                if (name == 'E') enemy->AddAbility(GameState::NewAbility("HM"));
                else enemy->AddAbility(GameState::NewAbility("TP"));
            } else if (!state->AddRobot(name, x, y)) {
                return nullptr;
            }
        }
    }
    if (file >> row || !state->player || state->Won()) return nullptr;
    if (!Spawner().IsConnected(state->field, walls)) return nullptr;
    return state;
}
