#ifndef REBOOT_H_
#define REBOOT_H_

#include <string>

#include "status.h"

class Reboot : public Status {
public:
    Status* Clone() const override;
    Reboot() = default;
    bool IsFinish() const override;
    void Finish();
    std::string Code() const override;
private:
    bool is_active_ = true;
};

#endif