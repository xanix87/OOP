#include "spawner.h"

#include <algorithm>
#include <queue>
#include "random_number.h"

bool Spawner::SpawnAll(GameState& state) {
    Field& field = state.field;
    int area = field.Width() * field.Height();
    if (!SpawnWalls(field, std::max(1, area / 30))) return false;
    SpawnRobot(state, 'P');
    for (int i = 0; i < std::max(1, area / 30); i++) {
        Robot* enemy = SpawnRobot(state, 'E');
        if (RandomNumber::engine() % 2 == 0) enemy->AddAbility(GameState::NewAbility("TP"));
        else enemy->AddAbility(GameState::NewAbility("HM"));
    }
    for (int i = 0; i < std::max(1, area / 40); i++) {
        SpawnRobot(state, 'F');
    }
    SpawnStatuses(field, state.level);
    return true;
}

Robot* Spawner::SpawnRobot(GameState& state, char name) {
    Point position = state.field.RandomEmptyPosition();
    return state.AddRobot(name, position.X(), position.Y());
}

bool Spawner::SpawnWalls(Field& field, int wall_count) {
    const int kMaxAttempts = 1000;
    for (int attempt = 0; attempt < kMaxAttempts; attempt++) {
        field.GenerateWalls(wall_count);
        if (IsConnected(field, wall_count)) return true;
        for (int y = 0; y < field.Height(); y++) {
            for (int x = 0; x < field.Width(); x++) {
                field.At(x, y).is_wall = false;
            }
        }
    }
    return false;
}

bool Spawner::IsConnected(const Field& field, int wall_count) const {
    std::queue<Point> queue;
    std::vector<std::vector<bool>> visited(field.Height(), std::vector<bool>(field.Width(), false));
    int first = 0;
    while (first < field.Width() * field.Height() &&
           field.At(first % field.Width(), first / field.Width()).is_wall) first++;
    if (first == field.Width() * field.Height()) return false;
    Point start(first % field.Width(), first / field.Width());
    visited[start.Y()][start.X()] = true;
    queue.push(start);
    int count = 0;
    const int dx[] = {0, 0, -1, 1};
    const int dy[] = {-1, 1, 0, 0};
    while (!queue.empty()) {
        Point current = queue.front();
        queue.pop();
        count++;
        for (int i = 0; i < 4; i++) {
            int x = current.X() + dx[i];
            int y = current.Y() + dy[i];
            if (!field.InBounds(x, y) || visited[y][x] || field.At(x, y).is_wall) continue;
            visited[y][x] = true;
            queue.push(Point(x, y));
        }
    }
    return count == field.Width() * field.Height() - wall_count;
}

void Spawner::SpawnStatuses(Field& field, int level) {
    std::vector<Cell*> free_cells;
    for (int y = 0; y < field.Height(); y++) {
        for (int x = 0; x < field.Width(); x++) {
            Cell& cell = field.At(x, y);
            if (!cell.is_wall && !cell.robot) free_cells.push_back(&cell);
        }
    }
    std::shuffle(free_cells.begin(), free_cells.end(), RandomNumber::engine);
    int size = static_cast<int>(free_cells.size());
    int count = std::min(size, size / 20 + std::min(size, level - 1) * std::max(1, size / 50));
    for (int i = 0; i < count; i++) {
        int first = RandomNumber::engine() % 4;
        free_cells[i]->statuses.push_back(GameState::NewStatus(first));
        if (RandomNumber::engine() % 4 == 0) {
            int second = (first + 1 + RandomNumber::engine() % 3) % 4;
            free_cells[i]->statuses.push_back(GameState::NewStatus(second));
        }
    }
}
