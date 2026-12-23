#include "renderer.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <string>
#include <vector>

#include "ability.h"
#include "cell.h"
#include "field.h"
#include "robot.h"
#include "status.h"

Renderer::Renderer() {
    #ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    #endif
}

void Renderer::ClearScreen() const {
    std::system("cls");
}

void Renderer::Draw(const Field& field, const Robot* player, const std::string mode) const {
    ClearScreen();
    DrawField(field, mode);
    DrawStats(player);
}

void Renderer::Draw(const Field& field, const Robot* player) const {
    Draw(field, player, "Standart");
}

void Renderer::DrawCellStandartMode(const Cell& cell) const {
    if (!cell.is_visible) std::cout << not_visible_;
    else if (cell.is_wall) std::cout << wall_;
    else {
        const Robot* robot = cell.robot;
        if (robot) std::cout << robot->Name();
        else std::cout << empty_;
    }
}

void Renderer::DrawCellEnemiesMode(const Cell& cell) const {
    const Robot* robot = cell.robot;
    if (robot && robot->NameIsEnemy()) std::cout << "\033[31m" << robot->Name() << "\033[0m";
    else if (!cell.is_visible) std::cout << not_visible_;
    else if (cell.is_wall) std::cout << wall_;
    else {
        if (robot) std::cout << robot->Name();
        else std::cout << empty_;
    }
}

void Renderer::DrawCellWallsMode(const Cell& cell) const {
    if (cell.is_wall) std::cout << "\033[44m \033[0m";
    else if (!cell.is_visible) std::cout << not_visible_;
    else {
        const Robot* robot = cell.robot;
        if (robot) std::cout << robot->Name();
        else std::cout << empty_;
    }
}

void Renderer::DrawCellStatusesMode(const Cell& cell) const {
    if (!cell.statuses.empty()) {
        std::string background = GetColorCode(cell.statuses[0]->Code(), true);
        std::cout << background;

        if (cell.statuses.size() == 2) {
            std::string foreground = GetColorCode(cell.statuses[1]->Code(), false);
            std::cout << foreground;
        }
        
        std::cout << status_;
        std::cout << "\033[0m";
    } else if (cell.is_wall) std::cout << wall_;
    else {
        const Robot* robot = cell.robot;
        if (robot) std::cout << robot->Name();
        else std::cout << empty_;
    }
}

void Renderer::DrawField(const Field& field, const std::string mode) const {
    int width = field.Width();
    int height = field.Height();
    
    std::cout << angular_border_;
    for (int x = 0; x < width; x++) {
        std::cout << horizontal_border_ << horizontal_border_;
    }
    std::cout << angular_border_ << '\n';

    for (int y = 0; y < height; y++) {
        std::cout << vertical_border_ << ' ';
        for (int x = 0; x < width; x++) {
            const Cell& cell = field.At(x, y);

            if (mode == "Standart") DrawCellStandartMode(cell);
            if (mode == "Enemies") DrawCellEnemiesMode(cell);
            if (mode == "Walls") DrawCellWallsMode(cell);
            if (mode == "Statuses") DrawCellStatusesMode(cell);
            
            std::cout << ' ';
        }
        std::cout << vertical_border_ << '\n';
    }

    std::cout << angular_border_;
    for (int x = 0; x < width; x++) {
        std::cout << horizontal_border_ << horizontal_border_;
    }
    std::cout << angular_border_ << '\n';
}

void Renderer::DrawField(const Field& field) const {
    DrawField(field, "Standart");
}

void Renderer::DrawStats(const Robot* robot) const {
    std::cout << "Player stats:\n";
    std::cout << "Health: " << robot->Health() << '\n';
    std::cout << "Damage: " << robot->Damage() << '\n';
    std::cout << "Energy: " << robot->Energy() << '\n';
    std::cout << "Experience: " << robot->Experience() << '\n';
    std::cout << "Rank: " << robot->Rank() << '\n';

    std::cout << "Abilities: ";
    if (robot->Abilities().empty()) {
        std::cout << "None";
    } else {
        for (Ability* ability : robot->Abilities()) {
            std::cout << ability->Code() << " ";
        }
    }
    std::cout << '\n';

    std::cout << "Statuses: ";
    if (robot->Statuses().empty()) {
        std::cout << "None";
    } else {
        for (Status* status : robot->Statuses()) {
            std::cout << status->Code() << " ";
        }
    }
    std::cout << '\n';
}

void Renderer::DrawWin(const Field& field) const {
    ClearScreen();
    DrawField(field);
    std::cout << "Player Victory!\n";
}

void Renderer::DrawLose(const Field& field) const {
    ClearScreen();
    DrawField(field);
    std::cout << "Player Defeat!\n";
}

std::string Renderer::GetColorCode(const std::string& code, bool is_background) const {
    int color = 0;
    if (code == "SHIE") color = 2;
    else if (code == "SLOW") color = 4;
    else if (code == "REBO") color = 3;
    else if (code == "BURN") color = 1;
    else return "";

    return "\033[" + std::to_string(is_background ? 40 + color : 30 + color) + "m";
}