#include "config.h"

// prints a heading line for menus
void printBanner(string title) {
    cout << "\n========================================\n";
    cout << "  " << title << "\n";
    cout << "========================================\n";
}

// recursively counts empty rooms (0) in the hostel grid
int countEmptyRoomsRecursive(int grid[][ROOMS_PER_FLOOR], int floor, int room) {
    if (floor >= FLOORS) {
        return 0; // stop when all floors are checked base case 
    }
    if (room >= ROOMS_PER_FLOOR) {
        return countEmptyRoomsRecursive(grid, floor + 1, 0); // move to next floor
    }
    int isVacant = (grid[floor][room] == 0) ? 1 : 0;
    return isVacant + countEmptyRoomsRecursive(grid, floor, room + 1);
}

// finds a student by reg number and returns a pointer to them
Student* findStudentById(Student students[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == targetId) {
            return &students[i];
        }
    }
    return nullptr;
}
// clears wrong input so the menu does not get stuck
void clearBadInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}