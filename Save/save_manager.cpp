#include "save_manager.h"
#include "random_number.h"

#include <filesystem>
#include <fstream>
#include "burn.h"
#include "reboot.h"
#include "shield.h"
#include "slowdown.h"
#include "spawner.h"
#include "fixed_levels.h"
#include "random_levels.h"

void SaveManager::WriteStatus(std::ostream& out, Status* status) const {
    out << " " << status->Code();
    if (Burn* burn = dynamic_cast<Burn*>(status)) {
        out << " " << burn->CountMoves() << " " << burn->FromPlayer();
    } else if (Slowdown* slow = dynamic_cast<Slowdown*>(status)) {
        out << " " << slow->CountMoves() << " " << slow->FirstTurn();
    } else if (Shield* shield = dynamic_cast<Shield*>(status)) {
        out << " " << shield->ShieldHealth();
    }
}

void SaveManager::WriteRobot(std::ostream& out, const Robot& robot) const {
    out << robot.Name() << " " << robot.Position().X() << " " << robot.Position().Y()
        << " " << robot.Health() << " " << robot.Energy() << " " << robot.Rank()
        << " " << robot.Experience() << " " << robot.Abilities().size();
    for (Ability* ability : robot.Abilities()) out << " " << ability->Code() << " " << ability->Level();
    out << " " << robot.Statuses().size();
    for (Status* status : robot.Statuses()) WriteStatus(out, status);
    out << '\n';
}

std::string SaveManager::Save(const GameState& state) const {
    const Difficulty& rules = state.difficulty;
    std::ofstream out("save.tmp");
    if (!out) return "Cannot open save.tmp";
    out << "ROBOTS 1\n" << state.mode << " " << state.level << " " << state.turn << " "
        << state.field.Width() << " " << state.field.Height() << " " << RandomNumber::engine << '\n';
    out << rules.level << " " << rules.one_ability << " " << rules.random_status << " "
        << rules.keep_status << " " << rules.no_upgrade << '\n';
    std::string target = state.target;
    if (target.empty()) target = "-";
    out << state.used << " " << state.ability_menu << " " << state.view << " "
        << target << " " << state.cursor.X() << " " << state.cursor.Y() << '\n';
    for (int y = 0; y < state.field.Height(); y++) {
        for (int x = 0; x < state.field.Width(); x++) {
            const Cell& cell = state.field.At(x, y);
            out << cell.is_wall << " " << cell.is_visible << " " << cell.statuses.size();
            for (Status* status : cell.statuses) WriteStatus(out, status);
            out << '\n';
        }
    }
    out << state.robots.size() << '\n';
    WriteRobot(out, *state.player);
    for (Robot* robot : state.robots) WriteRobot(out, *robot);
    out << "END\n";
    out.close();
    if (!out) return "Cannot write save.tmp";
    std::error_code error;
    std::filesystem::rename("save.tmp", "save.txt", error);
    if (error) return "Cannot replace save.txt";
    return "";
}

Status* SaveManager::ReadStatus(std::istream& in, bool cell) const {
    std::string code;
    int count;
    bool flag;
    if (!(in >> code)) return nullptr;
    if (code == "REBO") return new Reboot();
    if (!(in >> count) || count < 0 || count > kMaxStatusValue) return nullptr;
    if (code == "SHIE") {
        if (cell && count != 40) return nullptr;
        return new Shield(count);
    }
    if (!count || !(in >> flag)) return nullptr;
    if (code == "BURN") {
        if (cell && (flag || count != 4)) return nullptr;
        return new Burn(count, flag);
    }
    if (code == "SLOW") {
        if (cell && (!flag || count != 1)) return nullptr;
        return new Slowdown(count, flag);
    }
    return nullptr;
}

bool SaveManager::ReadField(std::istream& in, GameState& state) const {
    int walls = 0;
    for (int y = 0; y < state.field.Height(); y++) {
        for (int x = 0; x < state.field.Width(); x++) {
            Cell& cell = state.field.At(x, y);
            int count;
            if (!(in >> cell.is_wall >> cell.is_visible >> count) || count < 0 || count > 2) return false;
            if (cell.is_wall) {
                if (count) return false;
                walls++;
            }
            for (int i = 0; i < count; i++) {
                std::unique_ptr<Status> status(ReadStatus(in, true));
                if (!status || (i && cell.statuses[0]->Code() == status->Code())) return false;
                cell.statuses.push_back(status.release());
            }
        }
    }
    return Spawner().IsConnected(state.field, walls);
}

bool SaveManager::ReadAbilities(std::istream& in, Robot& robot, bool no_upgrade) const {
    int count;
    if (!(in >> count) || count < 0 || count > 4) return false;
    if (robot.Name() == 'F' && count != 0) return false;
    if (robot.NameIsEnemy() && count != 1) return false;

    for (int i = 0; i < count; i++) {
        std::string code;
        int level;
        if (!(in >> code >> level)) return false;
        if (robot.GetAbility(code)) return false;
        if (level < 1 || level > robot.Rank()) return false;
        if (no_upgrade && level > 1) return false;
        if (robot.NameIsEnemy()) {
            if (level != 1) return false;
            if (code != "TP" && code != "HM") return false;
        }

        Ability* ability = GameState::NewAbility(code);
        if (!ability) return false;
        robot.AddAbility(ability);
        for (int j = 1; j < level; j++) ability->Upgrade();
    }
    return robot.TotalAbilityLevel() <= robot.Rank();
}

bool SaveManager::ReadStatuses(std::istream& in, Robot& robot) const {
    int count;
    if (!(in >> count) || count < 0 || count > 4) return false;
    for (int i = 0; i < count; i++) {
        std::unique_ptr<Status> status(ReadStatus(in, false));
        if (!status || robot.HasStatus(status->Code())) return false;
        robot.AddStatus(status.release());
    }
    return true;
}

bool SaveManager::ReadRobot(std::istream& in, GameState& state, bool player) const {
    char name;
    int x, y, health, energy, rank, xp;
    if (!(in >> name >> x >> y >> health >> energy >> rank >> xp)) return false;
    if (player && name != 'P') return false;
    if (!player && name != 'E' && name != 'F') return false;

    Robot* robot = state.AddRobot(name, x, y);
    if (!robot) return false;
    if (!robot->RestoreStats(health, energy, rank, xp)) return false;
    if (!ReadAbilities(in, *robot, state.difficulty.no_upgrade)) return false;
    return ReadStatuses(in, *robot);
}

bool SaveManager::ValidTurn(const GameState& state) const {
    if (state.Won() && !state.NeedAbility()) return false;
    if (state.view < 0 || state.view > 4) return false;
    if (state.ability_menu && !state.CanUse()) return false;
    if (!state.field.InBounds(state.cursor.X(), state.cursor.Y())) return false;
    if (state.player->Abilities().empty() && (state.turn != 1 || state.level != 1 || state.used)) return false;
    for (int y = 0; y < state.field.Height(); y++) {
        for (int x = 0; x < state.field.Width(); x++) {
            const Cell& cell = state.field.At(x, y);
            bool near = state.InSight(x, y);
            if (near && !cell.is_visible) return false;
            if (!near && !cell.is_wall && cell.is_visible) return false;
        }
    }
    if (state.target.empty()) return true;
    if (state.target != "TP" && state.target != "DA") return false;
    if (state.NeedAbility() || !state.CanUse()) return false;
    Ability* ability = state.player->GetAbility(state.target);
    return ability && ability->CanUse(state.player->Energy());
}

std::unique_ptr<GameState> SaveManager::Read(std::istream& in, std::minstd_rand& engine) const {
    std::string title;
    int version, mode, level, turn, w, h;
    long long seed;
    if (!(in >> title >> version >> mode >> level >> turn >> w >> h >> seed)) return nullptr;
    if (title != "ROBOTS" || version != 1 || mode < 1 || mode > 3 || level < 1) return nullptr;
    if (mode == 1 && level > FixedLevels::kCount) return nullptr;
    if (mode == 2 && level > RandomLevels<5>::kCount) return nullptr;
    if (level > kMaxLevel || turn < 1 || turn > kMaxTurn) return nullptr;
    if (seed < 1 || seed > engine.max()) return nullptr;
    if (w < 6 || w > 99 || h < 6 || h > 99) return nullptr;
    engine.seed(seed);
    std::unique_ptr<GameState> state = std::make_unique<GameState>(w, h);
    state->mode = mode;
    state->level = level;
    state->turn = turn;
    Difficulty& rules = state->difficulty;
    if (!(in >> rules.level >> rules.one_ability >> rules.random_status >> rules.keep_status >> rules.no_upgrade))
        return nullptr;
    if (rules.level < 1 || rules.level > 3) return nullptr;
    int modifiers = rules.one_ability + rules.random_status + rules.keep_status + rules.no_upgrade;
    if (modifiers != rules.level - 1) return nullptr;
    int x, y;
    if (!(in >> state->used >> state->ability_menu >> state->view >> state->target >> x >> y)) return nullptr;
    if (state->target == "-") state->target.clear();
    state->cursor = Point(x, y);
    if (!ReadField(in, *state)) return nullptr;
    int count;
    if (!(in >> count) || count < 0 || count >= w * h) return nullptr;
    if (!ReadRobot(in, *state, true)) return nullptr;
    for (int i = 0; i < count; i++) {
        if (!ReadRobot(in, *state, false)) return nullptr;
    }
    if (!(in >> title) || title != "END") return nullptr;
    if (in >> title || !in.eof()) return nullptr;
    if (!ValidTurn(*state)) return nullptr;
    return state;
}

std::string SaveManager::Load(std::unique_ptr<GameState>& state) const {
    std::ifstream file("save.txt", std::ios::ate);
    if (!file) return "Cannot open save.txt";
    if (file.tellg() > kMaxFileSize) return "Save file too large";
    file.seekg(0);
    std::minstd_rand engine;
    std::unique_ptr<GameState> next = Read(file, engine);
    if (!next) return "Invalid save data";
    state = std::move(next);
    RandomNumber::engine = engine;
    return "";
}
