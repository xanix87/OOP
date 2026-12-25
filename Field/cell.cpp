#include "random_number.h"
#include "cell.h"

#include <cstdlib>

void Cell::ApplyStatuses() {
    if (!robot || statuses.empty()) return;
    int index = RandomNumber::engine() % statuses.size();
    for (Status* status : statuses) {
        robot->AddStatus(status->Clone());
    }
    delete statuses[index];
    statuses.erase(statuses.begin() + index);
}
