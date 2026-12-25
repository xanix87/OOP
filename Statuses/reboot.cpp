#include "reboot.h"

#include <string>

bool Reboot::IsFinish() const {
    return !is_active_;
}

void Reboot::Finish() {
    is_active_ = false;
}

std::string Reboot::Code() const {
    return "REBO";
}

Status* Reboot::Clone() const {
    return new Reboot(*this);
}
