#include "config.h"
#include "auth.h"
#include "storage.h"
#include "student.h"
#include "warden.h"
#include "maintenance.h"


int main() {
    // arrays to store rooms, students, tickets and leaves
    int roomGrid[FLOORS][ROOMS_PER_FLOOR] = {0};
    Student students[MAX_STUDENTS];
    int studentCount = 0;

    Ticket tickets[MAX_TICKETS];
    int ticketCount = 0;

    LeaveRequest leaves[MAX_LEAVES];
    int leaveCount = 0;

   // load old data from txt files when program starts
    loadSystemData(roomGrid, students, studentCount, tickets, ticketCount, leaves, leaveCount);

    // add one default student if no data is saved yet
    if (studentCount == 0) {
        students[0] = {2026076, "Ahmad Mustafa Khan", "pass123", 0, 0, 0.0, ""};
        roomGrid[0][0] = 2026076;
        studentCount = 1;
    }

    int roleChoice = -1;
    do {
        printBanner("HOSTEL-CONNECT | GIKI CS-101");
        cout << "1. Warden Portal\n";
        cout << "2. Student Portal\n";
        cout << "3. Maintenance Staff Portal\n";
        cout << "0. Save & Exit System\n";
        cout << "Select your role: ";

        cin >> roleChoice;
        if (cin.fail()) {
            clearBadInput();
            cout << "Invalid input. Please enter a number (0-3).\n";
            continue;
        }

        switch (roleChoice) {
            case 1:
                if (loginWarden()) {
                    // open warden portal
                    runWardenPortal(roomGrid, students, studentCount, leaves, leaveCount);
                }
                break;
            case 2: {
                Student* activeStudent = loginStudent(students, studentCount);
                if (activeStudent != NULL) {
                    // open student portal
                    runStudentPortal(activeStudent, tickets, ticketCount, leaves, leaveCount);
                }
                break;
            }
            case 3:
              if (loginMaintenance()) {
                // open maintenance portal
             runMaintenancePortal(tickets, ticketCount);
    }
    break;
            case 0:
                // save all data to txt files before closing
                saveSystemData(roomGrid, students, studentCount, tickets, ticketCount, leaves, leaveCount);
                cout << "All records saved. Exiting HOSTEL-CONNECT. Goodbye!\n";
                break;
            default:
                cout << "Invalid selection. Please choose 0-3.\n";
        }
    } while (roleChoice != 0);

    return 0;
}