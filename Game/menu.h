#ifndef MENU_H_
#define MENU_H_

#include "input.h"
#include "save_manager.h"
#include "renderer.h"
#include "custom_view.h"

class Menu {
public:
    void Run();
    void Finish(const std::string& message);
    Command Next(GameState& state, const std::string& message);
private:
    void Draw(const GameState& state, const std::string& message);
    void NewGame();
    void Play();
    void Settings();
    void Save();
    void Load();
    void Show(const std::string& text) const;

    Input input_;
    SaveManager saves_;
    Renderer<DefaultView> normal_;
    Renderer<CustomView> custom_;
    bool use_custom_ = false;
    std::unique_ptr<GameState> state_;
    std::string notice_;
};

#endif
