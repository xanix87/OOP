#ifndef LOG_H_
#define LOG_H_

#include <string>
#include "point.h"

class Log {
public:
    inline static bool enabled[4] = {};
    inline static bool split = false;
    inline static bool failed = false;
    inline static const std::string names[] = {"ProgramInfo", "GameInfo", "ProgramError", "GameError"};

    enum Type { ProgramInfo, GameInfo, ProgramError, GameError };
    static void Write(Type type, const std::string& text);

    static std::string At(Point p);
};

#endif
