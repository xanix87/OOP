#include "input.h"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#endif

bool Input::LoadKeys() {
    const std::string names[] = {
        "Up", "Down", "Left", "Right", "Ability", "Wait", "View", "Save", "Load", "Menu",
        "Area", "Range", "Heal", "Jump", "Back", "Confirm", "Normal", "Enemies", "Walls", "Statuses"
    };
    const int count = static_cast<int>(Command::Unknown);
    keys_ = defaults_;
    std::ifstream file("Config/controls.txt");
    std::string keys(defaults_.size(), ' ');
    std::string line, name, key, extra;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        if (!(row >> name >> key)) return false;
        if (row >> extra || key.size() != 1) return false;

        int index = 0;
        while (index < count && names[index] != name) index++;
        if (index == count) return false;
        if (keys[index] != ' ') return false;
        char c = std::tolower(static_cast<unsigned char>(key[0]));
        if (c < 33 || c > 126 || keys.find(c) != std::string::npos) return false;
        keys[index] = c;
    }
    if (keys.find(' ') != std::string::npos) return false;
    keys_ = keys;
    return true;
}

char Input::ReadKey() const {
#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        int key = _getch();
        if (key == 0 || key == 224) {
            _getch();
            return '\x01';
        }
        return std::tolower(key);
    }
#endif
    char key;
    if (!(std::cin >> key)) return 0;
    return std::tolower(static_cast<unsigned char>(key));
}

Command Input::ReadCommand() const {
    char key = ReadKey();
    if (!key) return Command::Menu;
    std::size_t index = keys_.find(key);
    if (index == std::string::npos) return Command::Unknown;
    return static_cast<Command>(index);
}

bool Input::ReadSize(int& w, int& h) const {
    std::string width, height;
    if (!(std::cin >> width >> height)) return false;
    if (width.size() > 2 || height.size() > 2) return false;
    if (width.find_first_not_of("0123456789") != std::string::npos ||
        height.find_first_not_of("0123456789") != std::string::npos) return false;
    w = std::atoi(width.c_str());
    h = std::atoi(height.c_str());
    return w >= 6 && w <= 99 && h >= 6 && h <= 99;
}

const std::string& Input::Keys() const {
    return keys_;
}
