#include "auth.h"

// checks warden username and password
bool loginWarden() {
    string user, pass;
    printBanner("WARDEN LOGIN");
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (user == WARDEN_USER && pass == WARDEN_PASS) {
        cout << "Login successful! Welcome, Warden.\n";
        return true;
    }
    cout << "Invalid Warden credentials.\n";
    return false;
}

// checks maintenance staff username and password
bool loginMaintenance() {
    string user, pass;
    printBanner("MAINTENANCE STAFF LOGIN");
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (user == MAINT_USER && pass == MAINT_PASS) {
        cout << "Login successful! Welcome, Maintenance Staff.\n";
        return true;
    }
    cout << "Invalid Maintenance credentials.\n";
    return false;
}

// finds student by reg number and returns a pointer to them
Student* loginStudent(Student students[], int studentCount) {
    int regId;
    string pass;
    printBanner("STUDENT LOGIN");
   cout << "Enter Reg #: ";

    if (!(cin >> regId)) {
        clearBadInput();
        cout << "Invalid input. Registration number must be numeric.\n";
        return nullptr;
    }

    // search for student using helper from utils.cpp
    Student* sPtr = findStudentById(students, studentCount, regId);
    if (sPtr == nullptr) {
        cout << "No student account found with Reg # " << regId << ".\n";
        return nullptr;
    }

    cout << "Enter Password: ";
    cin >> pass;

   if (pass == sPtr->password) {
        cout << "Login successful! Welcome, " << sPtr->name << ".\n";
        return sPtr;

    cout << "Incorrect password.\n";
    return nullptr;
}