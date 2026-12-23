#include <cstdlib>
#include <ctime>
#include <iostream>

#include "game.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << "Field size:\n";
    int width = 0;
    int height = 0;
    std::cin >> width >> height;

    Game game(width, height);
    game.Run();

    return 0;
}