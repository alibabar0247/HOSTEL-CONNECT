#ifndef AUTH_H
#define AUTH_H

#include "config.h"

// login functions made in auth.cpp
bool loginWarden();
bool loginMaintenance();
Student* loginStudent(Student students[], int studentCount);

#endif