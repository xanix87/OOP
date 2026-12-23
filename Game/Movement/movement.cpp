#include "movement.h"

#include <cstdlib>
#include <queue>
#include <vector>

#include "ability.h"
#include "ability_parameters.h"
#include "cell.h"
#include "field.h"
#include "robot.h"
#include "status.h"


void Movement::MovePlayer(Field& field, Robot*& player, int dx, int dy) {
    Point position = player->Position();
    int new_x = position.X() + dx;
    int new_y = position.Y() + dy;
    Move(field, player, new_x, new_y);
}

void Movement::MoveAllRobots(Field& field, std::vector<Robot*>& robots, 
                             Robot* player, int radius_visibility) {
    for (Robot* robot : robots) {
        if (!CanRobotMove(robot)) continue;

        Point robot_position = robot->Position();
        int robot_x = robot_position.X();
        int robot_y = robot_position.Y();
        Point player_position = player->Position();
        int player_x = player_position.X();
        int player_y = player_position.Y();
        int dist = robot_position.DistanceTo(player_position);
        bool is_enemy = robot->IsEnemy(player);

        if (is_enemy) {
            if (dist <= radius_visibility) {
                bool robot_has_low_health = robot->Health() <  robot->MaxHealth() / 2;
                if (robot_has_low_health) {
                    if (CanRobotUseAbility(robot)) {
                        AbilityParameters parameters;
                        parameters.caster = robot;
                        for (Ability* ability : robot->Abilities()) {
                            if (ability->Code() == "HM") {
                                while (robot->Health() < robot->MaxHealth()) {
                                    if (!robot->UseAbility("HM", parameters)) break;
                                }
                                break;
                            }
                            if (ability->Code() == "TP") {
                                int best_dist = dist;
                                int best_x = -1;
                                int best_y = -1;
                                int max_radius_telepotration = ability->AbilityRadius();
                                for (int dy = -max_radius_telepotration; dy <= max_radius_telepotration; dy++) {
                                    for (int dx = -max_radius_telepotration; dx <= max_radius_telepotration; dx++) {
                                        int new_x = robot_x + dx;
                                        int new_y = robot_y + dy;
                                        int new_dist = std::abs(player_x - new_x) + std::abs(player_y - new_y);
                                        int jump_dist = std::abs(dx) + std::abs(dy);
                                        if (field.InBounds(new_x, new_y) &&
                                            !field.At(new_x, new_y).is_wall && field.At(new_x, new_y).robot == nullptr &&
                                            new_dist > best_dist && jump_dist <= max_radius_telepotration) {
                                            best_dist = new_dist;
                                            best_x = new_x;
                                            best_y = new_y;
                                        }
                                    }
                                }

                                if (best_x != -1 && best_y != -1) {
                                    parameters.target = Point(best_x, best_y);
                                    if (robot->UseAbility("TP", parameters)) {
                                        field.At(robot_x, robot_y).robot = nullptr;
                                        field.SetRobot(robot);
                                    }
                                }
                                break;
                            }
                        }
                    } else {
                        int dx;
                        int dy;
                        if (robot_x > player_x) dx = 1;
                        else dx = -1;
                        if (robot_y > player_y) dy = 1;
                        else dy = -1;

                        if (field.InBounds(robot_x + dx, robot_y) &&
                            !field.At(robot_x + dx, robot_y).is_wall &&
                            field.At(robot_x + dx, robot_y).robot == nullptr &&
                            TryMove(field, robot, dx, 0)) {
                            Move(field, robot, robot_x + dx, robot_y);
                        } else {
                            if (field.InBounds(robot_x, robot_y + dy) &&
                                !field.At(robot_x, robot_y + dy).is_wall &&
                                field.At(robot_x, robot_y + dy).robot == nullptr &&
                                TryMove(field, robot, 0, dy)) {
                                Move(field, robot, robot_x, robot_y + dy);
                            }
                        }
                    }
                } else {
                    MoveToPlayer(field, robot, player);
                }

            }
        } else {
            int dx = std::rand() % 3 - 1;
            int dy = std::rand() % 3 - 1;

            if (TryMove(field, robot, dx, dy)) {
                int new_x = robot_x + dx;
                int new_y = robot_y + dy;
                Move(field, robot, new_x, new_y);
            }
        }
    }
}

bool Movement::TryMove(Field& field, Robot* robot, int dx, int dy) const {
    int step_sum = std::abs(dx) + std::abs(dy);
    if (step_sum != 1) return false;

    Point position = robot->Position();
    int x = position.X();
    int y = position.Y();

    int new_x = x + dx;
    int new_y = y + dy;

    if (!field.InBounds(new_x, new_y)) return false;

    const Cell& cell = field.At(new_x, new_y);

    if (cell.is_wall) return false;

    return true;
}

bool Movement::CanRobotMove(Robot* robot) const {
    return !robot->HasStatus("SLOW");
}

bool Movement::CanRobotUseAbility(Robot* robot) const {
    return !robot->HasStatus("REBO");
}

void Movement::Move(Field& field, Robot* robot, int new_x, int new_y) {
    Cell& cell = field.At(new_x, new_y);

    if (cell.robot == nullptr) {
        field.RemoveRobot(robot);
        robot->ChangePosition(new_x, new_y);
        field.SetRobot(robot);

        if (!cell.statuses.empty()) {
            int random_index = std::rand() % cell.statuses.size();
            Status* new_status = cell.statuses[random_index];
            robot->AddStatus(new_status);
            cell.statuses.erase(cell.statuses.begin() + random_index);
        }
    } else {
        robot->Interplay(cell.robot);
    }
}

void Movement::MoveToPlayer(Field& field, Robot* robot, Robot* player) {
    Point start = robot->Position();
    Point end = player->Position();
    int width = field.Width();
    int height = field.Height();
    std::queue<Point> queue;
    std::vector<std::vector<Point>> parent(height, std::vector<Point>(width, Point(-1, -1)));
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    visited[start.Y()][start.X()] = true;
    queue.push(start);

    bool found = false;

    while (!queue.empty()) {
        Point current = queue.front();
        queue.pop();

        if (current.X() == end.X() && current.Y() == end.Y()) {
            found = true;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int new_x = current.X() + dx[i];
            int new_y = current.Y() + dy[i];

            if (field.InBounds(new_x, new_y) && !field.At(new_x, new_y).is_wall && !visited[new_y][new_x]) {
                visited[new_y][new_x] = true;
                parent[new_y][new_x] = current;
                queue.push(Point(new_x, new_y));
            }
        }
    }

    if (found) {
        Point current = end;
        Point next_step = end;

        while (current.X() != start.X() || current.Y() != start.Y()) {
            next_step = current;
            current = parent[current.Y()][current.X()];
        }

        const Cell& cell = field.At(next_step.X(), next_step.Y());
        if (cell.robot == nullptr || cell.robot == player) {
            Move(field, robot, next_step.X(), next_step.Y());
        }
    }
}
