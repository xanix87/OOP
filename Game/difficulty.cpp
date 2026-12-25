#include "difficulty.h"
#include "random_number.h"

void Difficulty::Set(int value) {
    if (value < 1 || value > 3) return;
    level = value;
    bool active[4] = {};
    int options[] = {0, 1, 2, 3};
    for (int i = 0; i < level - 1; i++) {
        int index = i + RandomNumber::engine() % (4 - i);
        int temp = options[i];
        options[i] = options[index];
        options[index] = temp;
        active[options[i]] = true;
    }
    one_ability = active[0];
    random_status = active[1];
    keep_status = active[2];
    no_upgrade = active[3];
}
