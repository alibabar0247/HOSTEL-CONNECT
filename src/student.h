#ifndef STUDENT_H
#define STUDENT_H

#include <string>
using namespace std;

const int MAX_STUDENTS = 50;

// One student account, created by IT staff.
struct Student {
    string regNo;
    string pin;     // 4 digits, stored as text
};

// Adds a new account. count is passed BY REFERENCE so the function can increase it.
// Returns false if regNo already exists, PIN is not exactly 4 digits, or the array is full.
bool createAccount(Student students[], int &count, string regNo, string pin);

// Returns a POINTER to the student with this regNo, or nullptr if not found.
Student* findStudent(Student students[], int count, string regNo);

// Returns true only if the regNo exists and the PIN matches.
bool loginStudent(Student students[], int count, string regNo, string pin);

#endif
