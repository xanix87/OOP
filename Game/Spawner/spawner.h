#ifndef SPAWNER_H_
#define SPAWNER_H_

#include "game_state.h"

class Spawner {
public:
    bool SpawnAll(GameState& state);
    bool IsConnected(const Field& field, int wall_count) const;
private:
    Robot* SpawnRobot(GameState& state, char name);
    bool SpawnWalls(Field& field, int wall_count);
    void SpawnStatuses(Field& field, int level);
};

#endif
