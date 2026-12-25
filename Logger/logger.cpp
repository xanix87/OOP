#include "logger.h"

#include <fstream>

template<bool split>
bool Logger<split>::Write(const std::string& name, const std::string& text, bool error) {
    std::string file = "game.log";
    if (split) {
        if (error) file = "error.log";
        else file = "info.log";
    }
    std::ofstream out(file, std::ios::app);
    out << "[" << name << "] " << text << '\n';
    out.close();
    return out.good();
}

template class Logger<true>;
template class Logger<false>;
