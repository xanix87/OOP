#ifndef RENDERER_H_
#define RENDERER_H_

#include <string>

#include "cell.h"
#include "field.h"
#include "robot.h"

class Renderer {
public:
    Renderer();

    void ClearScreen() const;

    void Draw(const Field& field, const Robot* player, const std::string mode) const;
    void Draw(const Field& field, const Robot* player) const;

    void DrawCellStandartMode(const Cell& cell) const;
    void DrawCellEnemiesMode(const Cell& cell) const;
    void DrawCellWallsMode(const Cell& cell) const;
    void DrawCellStatusesMode(const Cell& cell) const;

    void DrawField(const Field& field, const std::string mode) const;
    void DrawField(const Field& field) const;
    void DrawStats(const Robot* robot) const;

    void DrawWin(const Field& field) const;
    void DrawLose(const Field& field) const;
private:
    std::string GetColorCode(const std::string& code, bool is_background) const;

    const char horizontal_border_ = '-';
    const char vertical_border_ = '|';
    const char angular_border_ = '%';

    const char wall_ = '#';
    const char empty_ = '.';
    const char not_visible_ = ' ';
    const char status_ = 's';
};

#endif