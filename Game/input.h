#ifndef INPUT_H_
#define INPUT_H_

#include <string>
#include "command.h"

class Input {
public:
    bool LoadKeys();
    char ReadKey() const;
    bool ReadSize(int& w, int& h) const;
    Command ReadCommand() const;
    const std::string& Keys() const;
private:
    const std::string defaults_ = "wsaduevplm1234bfnrty";
    std::string keys_ = defaults_;
};

#endif
