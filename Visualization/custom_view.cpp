#include "custom_view.h"

#include <fstream>
#include <set>

bool CustomView::Load() {
    std::ifstream file("Config/view.txt");
    if (!file) return false;

    std::map<std::string, std::pair<char, int>> styles;
    std::set<int> status_colors;
    std::string id, symbol;
    int color;
    while (file >> id) {
        if (!styles_.count(id) || styles.count(id)) return false;
        if (!(file >> symbol >> color)) return false;
        if (symbol.size() != 1 || symbol[0] < 33 || symbol[0] > 126) return false;
        if (color < 0 || color > 9 || color == 8) return false;

        if (id == "BURN" || id == "SLOW" || id == "REBO" || id == "SHIE") {
            if (color == 9 || status_colors.count(color)) return false;
            status_colors.insert(color);
        }
        styles[id] = {symbol[0], color};
    }
    if (!file.eof() || styles.size() != styles_.size()) return false;
    styles_ = styles;
    return true;
}
