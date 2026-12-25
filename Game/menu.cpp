#include "menu.h"

#include <iostream>
#include "game.h"
#include "log.h"
#include "fixed_levels.h"
#include "random_levels.h"
#include "infinite_levels.h"

#ifdef _WIN32
#include <windows.h>
#endif

void Menu::Show(const std::string& text) const {
    std::cout << text << '\n' << std::flush;
}

void Menu::Run() {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD flags = 0;
    if (GetConsoleMode(output, &flags)) SetConsoleMode(output, flags | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
    if (!input_.LoadKeys()) Show("Invalid controls.txt. Using default keys.");
    while (true) {
        Show("\nROBOTS\n1 New game\n2 Load game\n3 Settings\n4 Exit");
        char key = input_.ReadKey();
        if (!key || key == '4') break;
        if (key == '1') NewGame();
        else if (key == '2') Load();
        else if (key == '3') Settings();
        else Show("Unknown command");
        if (state_) Play();
        if (!notice_.empty()) {
            Show(notice_);
            notice_.clear();
        }
        if (Log::failed) Show("Cannot write log file");
    }
    Log::Write(Log::ProgramInfo, "Exit");
}

void Menu::Settings() {
    while (true) {
        Show("\nSettings (press a number to change)");
        for (int i = 0; i < 4; i++) {
            std::string line = std::to_string(i + 1) + " " + Log::names[i];
            if (Log::enabled[i]) Show(line + " ON");
            else Show(line + " OFF");
        }
        if (Log::split) Show("5 Logs: info.log and error.log");
        else Show("5 Logs: game.log");
        if (use_custom_) Show("6 View: custom");
        else Show("6 View: default");
        Show("7 Reload controls\n0 Back");
        char key = input_.ReadKey();
        if (!key || key == '0') return;
        if (key >= '1' && key <= '4') {
            int i = key - '1';
            Log::enabled[i] = !Log::enabled[i];
        } else if (key == '5') Log::split = !Log::split;
        else if (key == '6') {
            if (use_custom_) use_custom_ = false;
            else if (custom_.Load()) use_custom_ = true;
            else {
                Show("Invalid view.txt. Using default view.");
                Log::Write(Log::ProgramError, "Invalid view.txt");
            }
        } else if (key == '7') {
            if (input_.LoadKeys()) Show("Keys loaded");
            else {
                Show("Invalid controls.txt. Using default keys.");
                Log::Write(Log::ProgramError, "Invalid controls.txt");
            }
        } else Show("Unknown command");
    }
}

void Menu::NewGame() {
    Show("1 Fixed levels\n2 Random levels\n3 Infinite levels\n0 Back");
    char mode = input_.ReadKey();
    if (!mode || mode == '0') return;
    if (mode < '1' || mode > '3') return Show("Unknown mode");
    Show("1 Easy (no modifiers)\n2 Normal (one modifier)\n3 Hard (two modifiers)\n0 Back");
    char key = input_.ReadKey();
    if (!key || key == '0') return;
    if (key < '1' || key > '3') return Show("Unknown difficulty");
    int w = 0, h = 0;
    if (mode != '1') {
        while (true) {
            Show("Width Height:");
            if (input_.ReadSize(w, h)) break;
            if (!std::cin) return;
            Show("Size must be (6 to 99)\nTry again");
        }
    }
    Difficulty rules;
    rules.Set(key - '0');
    if (mode == '1') Game<FixedLevels>().Start(state_, w, h, rules);
    else if (mode == '2') Game<RandomLevels<5>>().Start(state_, w, h, rules);
    else Game<InfiniteLevels>().Start(state_, w, h, rules);
    if (!state_) {
        if (mode == '1') notice_ = "Missing or invalid level file";
        else notice_ = "Cannot create field after 1000 tries";
        Log::Write(Log::ProgramError, notice_);
    }
}

void Menu::Draw(const GameState& state, const std::string& message) {
    if (use_custom_) custom_.Draw(state, input_.Keys(), message);
    else normal_.Draw(state, input_.Keys(), message);
}

void Menu::Save() {
    Log::Write(Log::ProgramInfo, "Save game");
    notice_ = saves_.Save(*state_);
    if (!notice_.empty()) {
        Log::Write(Log::ProgramError, notice_);
        return;
    }
    notice_ = "Game saved";
    Log::Write(Log::ProgramInfo, notice_);
}

void Menu::Load() {
    Log::Write(Log::ProgramInfo, "Load game");
    notice_ = saves_.Load(state_);
    if (!notice_.empty()) {
        Log::Write(Log::ProgramError, notice_);
        return;
    }
    notice_ = "Game loaded";
    Log::Write(Log::ProgramInfo, notice_);
}

Command Menu::Next(GameState& state, const std::string& message) {
    if (!message.empty()) notice_ = message;
    if (Log::failed) notice_ += " Cannot write log file";
    Draw(state, notice_);
    notice_.clear();
    return input_.ReadCommand();
}

void Menu::Play() {
    while (state_) {
        Command command;
        if (state_->mode == 1) command = Game<FixedLevels>().Run(state_, *this);
        else if (state_->mode == 2) command = Game<RandomLevels<5>>().Run(state_, *this);
        else command = Game<InfiniteLevels>().Run(state_, *this);
        if (command == Command::Menu) {
            Log::Write(Log::ProgramInfo, "Back to menu");
            state_.reset();
        } else if (command == Command::Load) {
            Load();
        } else if (command == Command::Save) {
            Save();
        }
    }
}

void Menu::Finish(const std::string& message) {
    Draw(*state_, message);
}
