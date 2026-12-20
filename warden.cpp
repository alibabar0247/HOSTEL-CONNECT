#include "warden.h"

// Print the 2x5 room layout and count how many rooms are empty
void viewRoomGrid(int roomGrid[][ROOMS_PER_FLOOR]) {
    printBanner("2D ROOM OCCUPANCY GRID");

    for (int f = 0; f < FLOORS; f++) {
        cout << "Floor " << (f + 1) << ": ";
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            if (roomGrid[f][r] == 0) {
                cout << "[R" << (r + 1) << ": Empty] ";
            } else {
                cout << "[R" << (r + 1) << ": " << roomGrid[f][r] << "] ";
            }
        }
        cout << "\n";
    }
// Start counting empty rooms from the first room on floor 0
    int emptyRooms = countEmptyRoomsRecursive(roomGrid, 0, 0);
    int totalRooms = FLOORS * ROOMS_PER_FLOOR;
    cout << "\nTotal Empty Rooms: " << emptyRooms << " / " << totalRooms << "\n";
}

// 2. Register a new student and assign them an empty room
void registerStudent(int roomGrid[][ROOMS_PER_FLOOR],
                     Student students[], int& studentCount) {
    printBanner("REGISTER STUDENT & ASSIGN ROOM");

    if (studentCount >= MAX_STUDENTS) {
        cout << "Hostel is full! Maximum " << MAX_STUDENTS << " students allowed.\n";
        return;
    }

    int regId;
    cout << "Enter Student Reg # (e.g., 2026098): ";
    cin >> regId;
    if (cin.fail() || regId <= 0) {
        clearBadInput();
        cout << "Invalid Reg #.\n";
        return;
    }

    // Check if this Registeration number  already exists
    if (findStudentById(students, studentCount, regId) != NULL) {
        cout << "Student with Reg # " << regId << " is already registered.\n";
        return;
    }

    string fullName;
    cin.ignore();
    cout << "Enter Student Full Name: ";
    getline(cin, fullName);// Read full name including spaces
    if (fullName == "") {
        cout << "Name cannot be empty.\n";
        return;
    }

    string pass;
    cout << "Set Login Password (no spaces): ";
    cin >> pass;

    int floorNum, roomNum;
    cout << "Select Floor (1 - " << FLOORS << "): ";
    cin >> floorNum;
    if (cin.fail() || floorNum < 1 || floorNum > FLOORS) {
        clearBadInput();
        cout << "Invalid floor number.\n";
        return;
    }

    cout << "Select Room (1 - " << ROOMS_PER_FLOOR << "): ";
    cin >> roomNum;
    if (cin.fail() || roomNum < 1 || roomNum > ROOMS_PER_FLOOR) {
        clearBadInput();
        cout << "Invalid room number.\n";
        return;
    }

    // Subtract 1 because users enter 1-2 for floors and 1-5 for rooms , while C++ arrays start at index 0
    int f = floorNum - 1;
    int r = roomNum - 1;

    if (roomGrid[f][r] != 0) {
        cout << "Room is already occupied by Reg # " << roomGrid[f][r] << ".\n";
        return;
    }

    // Store student details in the students array
    students[studentCount].id = regId;
    students[studentCount].name = fullName;
    students[studentCount].password = pass;
    students[studentCount].floor = f;
    students[studentCount].room = r;
    students[studentCount].dues = 0.0;
    students[studentCount].fineReason = "";

    // Mark room as occupied and increase total student count
    roomGrid[f][r] = regId;
    studentCount++;

    cout << "Success! " << fullName << " assigned to Floor " << floorNum << ", Room " << roomNum << ".\n";
}

// 3. Search a student and move them to another empty room
void swapStudentRoom(int roomGrid[][ROOMS_PER_FLOOR],
                     Student students[], int studentCount) {
    printBanner("LOOKUP STUDENT & SWAP ROOM");

    int regId;
    cout << "Enter Student Reg #: ";
    cin >> regId;
    if (cin.fail()) {
        clearBadInput();
        cout << "Invalid Reg #.\n";
        return;
    }
// Returns pointer to the original record in students[] (NULL if missing)
    Student* sPtr = findStudentById(students, studentCount, regId);
    if (sPtr == NULL) {
        cout << "Student not found.\n";
        return;
    }
// Display current student details before confirming room swap
    cout << "\nName        : " << sPtr->name << "\n";
    cout << "Reg #       : " << sPtr->id << "\n";
    if (sPtr->floor == -1 || sPtr->room == -1) {
        cout << "Current Room: Not Assigned\n";
    } else {
        cout << "Current Room: Floor " << (sPtr->floor + 1) << ", Room " << (sPtr->room + 1) << "\n";
    }
    cout << "Pending Dues: PKR " << sPtr->dues << "\n";

    int choice;
    cout << "\nEnter 1 to change room, or 0 to go back: ";
    cin >> choice;
    if (cin.fail() || choice != 1) {
        if (cin.fail()) clearBadInput();
        return;
    }

    int newFloor, newRoom;
    cout << "Enter New Floor (1 - " << FLOORS << "): ";
    cin >> newFloor;
    if (cin.fail() || newFloor < 1 || newFloor > FLOORS) {
        clearBadInput();
        cout << "Invalid floor number.\n";
        return;
    }

    cout << "Enter New Room (1 - " << ROOMS_PER_FLOOR << "): ";
    cin >> newRoom;
    if (cin.fail() || newRoom < 1 || newRoom > ROOMS_PER_FLOOR) {
        clearBadInput();
        cout << "Invalid room number.\n";
        return;
    }

    int nf = newFloor - 1;
    int nr = newRoom - 1;

    if (roomGrid[nf][nr] != 0) {
        cout << "That room is already occupied by Reg # " << roomGrid[nf][nr] << ".\n";
        return;
    }

    // Empty the old room first
    if (sPtr->floor != -1 && sPtr->room != -1) {
        roomGrid[sPtr->floor][sPtr->room] = 0;
    }

    // Save the new room
    sPtr->floor = nf;
    sPtr->room = nr;
    roomGrid[nf][nr] = sPtr->id;

    cout << "Room updated to Floor " << newFloor << ", Room " << newRoom << "!\n";
}

// 4. View leave requests and set it to Approved or Rejected
void reviewLeaves(LeaveRequest leaves[], int leaveCount) {
    printBanner("STUDENT LEAVE REQUESTS");

    if (leaveCount == 0) {
        cout << "No leave requests found.\n";
        return;
    }

    for (int i = 0; i < leaveCount; i++) {
        cout << "Leave ID: " << leaves[i].leaveId
             << " | Reg #: " << leaves[i].studentId
             << " | Days: " << leaves[i].days
             << " | Reason: " << leaves[i].reason
             << " | Status: " << leaves[i].status << "\n";
    }

    int targetId;
    cout << "\nEnter Leave ID to review (0 to go back): ";
    cin >> targetId;
    if (cin.fail() || targetId == 0) {
        if (cin.fail()) clearBadInput();
        return;
    }

    for (int i = 0; i < leaveCount; i++) {
        if (leaves[i].leaveId == targetId) {
            int decision;
            cout << "1. Approve\n2. Reject\nEnter choice: ";
            cin >> decision;

            if (decision == 1) {
                leaves[i].status = "Approved";
                cout << "Leave Approved!\n";
            } else if (decision == 2) {
                leaves[i].status = "Rejected";
                cout << "Leave Rejected!\n";
            } else {
                if (cin.fail()) clearBadInput();
                cout << "Invalid choice.\n";
            }
            return;
        }
    }

    cout << "Leave ID not found.\n";
}

// 5. Add a fine to a student's dues
void issueFine(Student students[], int studentCount) {
    printBanner("ISSUE HOSTEL FINE");

    int regId;
    cout << "Enter Student Reg #: ";
    cin >> regId;
    if (cin.fail()) {
        clearBadInput();
        cout << "Invalid Reg #.\n";
        return;
    }

    Student* sPtr = findStudentById(students, studentCount, regId);
    if (sPtr == NULL) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Student: " << sPtr->name << " | Current Dues: PKR " << sPtr->dues << "\n";

    double amount;
    cout << "Enter Fine Amount (PKR): ";
    cin >> amount;
    if (cin.fail() || amount <= 0) {
        clearBadInput();
        cout << "Invalid amount.\n";
        return;
    }

    string reason;
    cin.ignore();
    cout << "Enter Fine Reason: ";
    getline(cin, reason);
    if (reason == "") {
        reason = "Hostel rule violation";
    }

    sPtr->dues = sPtr->dues + amount;
    sPtr->fineReason = reason;

    cout << "Fine added! New Dues: PKR " << sPtr->dues << "\n";
}

// Main Warden Menu
void runWardenPortal(int roomGrid[][ROOMS_PER_FLOOR],
                     Student students[], int& studentCount,
                     LeaveRequest leaves[], int leaveCount) {
    int choice = -1;
    do {
        printBanner("WARDEN PORTAL");
        cout << "1. View 2D Room Grid & Empty Rooms\n";
        cout << "2. Register New Student & Assign Room\n";
        cout << "3. Lookup Student & Swap Room\n";
        cout << "4. Approve / Reject Leave Requests\n";
        cout << "5. Issue Hostel Fine\n";
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        cin >> choice;
        if (cin.fail()) {
            clearBadInput();
            cout << "Please enter a number (0-5).\n";
            continue;
        }

        switch (choice) {
            case 1:
                viewRoomGrid(roomGrid);
                break;
            case 2:
                registerStudent(roomGrid, students, studentCount);
                break;
            case 3:
                swapStudentRoom(roomGrid, students, studentCount);
                break;
            case 4:
                reviewLeaves(leaves, leaveCount);
                break;
            case 5:
                issueFine(students, studentCount);
                break;
            case 0:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid option. Choose 0-5.\n";
        }
    } while (choice != 0);
}