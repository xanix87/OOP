#ifndef SAVE_MANAGER_H_
#define SAVE_MANAGER_H_

#include <random>
#include <iosfwd>
#include "game_state.h"

class SaveManager {
public:
    std::string Save(const GameState& state) const;
    std::string Load(std::unique_ptr<GameState>& state) const;
private:
    static constexpr int kMaxFileSize = 4000000;
    static constexpr int kMaxLevel = 10000000;
    static constexpr int kMaxTurn = 1000000000;
    static constexpr int kMaxStatusValue = 100000000;

    void WriteStatus(std::ostream& out, Status* status) const;
    void WriteRobot(std::ostream& out, const Robot& robot) const;
    Status* ReadStatus(std::istream& in, bool cell) const;
    bool ReadAbilities(std::istream& in, Robot& robot, bool no_upgrade) const;
    bool ReadStatuses(std::istream& in, Robot& robot) const;
    bool ReadRobot(std::istream& in, GameState& state, bool player) const;
    bool ReadField(std::istream& in, GameState& state) const;
    bool ValidTurn(const GameState& state) const;
    std::unique_ptr<GameState> Read(std::istream& in, std::minstd_rand& engine) const;
};

#endif
