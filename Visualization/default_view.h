#ifndef DEFAULT_VIEW_H_
#define DEFAULT_VIEW_H_

#include <map>
#include <string>

class DefaultView {
public:
    DefaultView();
    bool Load();
    std::string CellText(int mode, const std::string& name) const;
    std::string StatusText(const std::string& first, const std::string& second = "") const;
protected:
    std::map<std::string, std::pair<char, int>> styles_;
};

#endif
