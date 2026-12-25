#ifndef DIFFICULTY_H_
#define DIFFICULTY_H_

struct Difficulty {
    int level = 1;
    bool one_ability = false;
    bool random_status = false;
    bool keep_status = false;
    bool no_upgrade = false;

    void Set(int value);
};

#endif
