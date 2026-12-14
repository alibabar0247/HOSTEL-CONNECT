#ifndef WARDEN_H
#define WARDEN_H

#include "config.h"

void runWardenPortal(int roomGrid[][ROOMS_PER_FLOOR],
                     Student students[], int& studentCount,
                     LeaveRequest leaves[], int leaveCount);

#endif