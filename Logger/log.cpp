#include "log.h"
#include "logger.h"

void Log::Write(Type type, const std::string& text) {
    if (!enabled[type]) return;
    bool error = type == ProgramError || type == GameError;
    bool ok;
    if (split) ok = Logger<true>::Write(names[type], text, error);
    else ok = Logger<false>::Write(names[type], text, error);
    if (!ok) failed = true;
}

std::string Log::At(Point p) {
    return "(" + std::to_string(p.X()) + "," + std::to_string(p.Y()) + ")";
}
