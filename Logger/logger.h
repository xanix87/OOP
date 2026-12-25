#ifndef LOGGER_H_
#define LOGGER_H_

#include <string>

template<bool split>
class Logger {
public:
    static bool Write(const std::string& name, const std::string& text, bool error);
};

#endif
