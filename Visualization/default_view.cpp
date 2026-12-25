#include "default_view.h"

DefaultView::DefaultView() {
    for (int mode = 1; mode <= 4; mode++) {
        std::string id = std::to_string(mode);
        for (char name : std::string("PEF#.")) styles_[id + name] = {name, 9};
    }
    styles_["2E"] = {'E', 1};
    styles_["3#"] = {'#', 4};
    styles_["BURN"] = {'s', 1};
    styles_["SLOW"] = {'s', 4};
    styles_["SHIE"] = {'s', 2};
    styles_["REBO"] = {'s', 3};
}

std::string DefaultView::CellText(int mode, const std::string& name) const {
    const std::pair<char, int>& style = styles_.at(std::to_string(mode) + name);
    if (style.second == 9) return std::string(1, style.first);
    return "\033[" + std::to_string(30 + style.second) + "m" + style.first + "\033[0m";
}

std::string DefaultView::StatusText(const std::string& first, const std::string& second) const {
    const std::pair<char, int>& style = styles_.at(first);
    std::string text = "\033[" + std::to_string(40 + style.second) + "m";
    if (!second.empty()) text += "\033[" + std::to_string(30 + styles_.at(second).second) + "m";
    return text + style.first + "\033[0m";
}

bool DefaultView::Load() {
    return true;
}
