#ifndef RENDERER_H_
#define RENDERER_H_

#include "game_state.h"

template<class View>
class Renderer {
public:
    bool Load();
    void Draw(const GameState& state, const std::string& keys, const std::string& message) const;
private:
    View view_;
    std::string DrawCell(const Cell& cell, int mode) const;
    void DrawStats(const GameState& state) const;
    char Key(const std::string& keys, Command command) const;
    void DrawKeys(const GameState& state, const std::string& keys) const;
    void DrawStatusColors() const;
};

#endif
