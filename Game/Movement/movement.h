#ifndef MOVEMENT_H_
#define MOVEMENT_H_

#include <vector>

#include "field.h"
#include "robot.h"

class Movement {
public:
    Movement() = default;
    void MovePlayer(Field& field, Robot*& player, int dx, int dy);
    void MoveAllRobots(Field& field, std::vector<Robot*>& robots,
                       Robot* player, int radius_visibility);
    bool TryMove(Field& field, Robot* robot, int dx, int dy) const;
    bool CanRobotMove(Robot* robot) const;
    bool CanRobotUseAbility(Robot* robot) const;
private:
    void Move(Field& field, Robot* robot, int new_x, int new_y);
    void MoveToPlayer(Field& field, Robot* robot, Robot* player);
};

#endif