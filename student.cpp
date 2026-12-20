#include "student.h"    // Connect this file to its header file


void viewStudentProfile(Student* activeStudent) {    // Function to show the loggedin students profile room and fines
    printBanner("MY PROFILE, ROOM & FINES");    // Print a heading banner
    cout << "Name         : " << activeStudent->name << "\n";   // print students name
    cout << "Reg #        : " << activeStudent->id << "\n";    // print students registration ID

    // Check if the Warden has assigned a room yet -1 means not assigned
    if (activeStudent->floor == -1 || activeStudent->room == -1) {
        cout << "Assigned Room: Not Assigned Yet\n";
    } else {
        // Add +1 because arrays start at 0 but floorsandrooms start at 1
        cout << "Assigned Room: Floor " << (activeStudent->floor + 1)
             << ", Room " << (activeStudent->room + 1) << "\n";
    }

    cout << "Pending Dues : PKR " << activeStudent->dues << "\n";  //print pending dues
    if (activeStudent->dues > 0) { // Check if the student actually owes money
        cout << "Fine Reason  : " << activeStudent->fineReason << "\n";  // Print the reason for the fine
    }
}


void applyForLeave(Student* activeStudent, LeaveRequest leaves[], int& leaveCount) {  // Function to let the student submit a leave request
    printBanner("APPLY FOR LEAVE");    // Print a heading banner

    if (leaveCount >= MAX_LEAVES) {            // Check if the leaves array is full
        cout << "Cannot submit more leave requests (limit reached).\n";
        return;     // Exit the function early
    }

    string reason;    //declared reason as string
    int days;         //declared days

    cin.ignore(); // clear leftover Enter key from menu input
    cout << "Enter reason for leave: ";          // ask the student for the reason
    getline(cin, reason);                // read the full line of text

    cout << "Enter number of days: ";      // ask for the number of days
    if (!(cin >> days) || days <= 0) {     // check if input is invalid
        clearBadInput();       // reset cin if user typed letters
        cout << "Invalid number of days.\n";   // show error message
        return;     // exit the function early
    }

    
    leaves[leaveCount].leaveId = 101 + leaveCount;   // assigns a unique Leave ID starting at 101
    leaves[leaveCount].studentId = activeStudent->id;  // save this students ID with the leave request
    leaves[leaveCount].reason = reason; // save the reason
    leaves[leaveCount].days = days;    // save the number of days
    leaves[leaveCount].status = "Pending";    // set default status to Pending

    cout << "Leave submitted! Your Leave ID is #" << leaves[leaveCount].leaveId << "\n";
    leaveCount++; // Incrmeant total leave count
}


void submitComplaint(Student* activeStudent, Ticket tickets[], int& ticketCount) {  // function to let the student submit a maintenance complaint
    printBanner("SUBMIT MAINTENANCE COMPLAINT");  // print a heading banner

    if (ticketCount >= MAX_TICKETS) {       // check if the tickets array is full
        cout << "Ticket list is full.\n";    // Show full list message
        return;       // Exit the function early
    }

    string issue;      //declaring issue as string
    cin.ignore(); 
    cout << "Describe the problem (e.g., broken fan or light): "; // ask the student to describe the problem
    getline(cin, issue);

    
    tickets[ticketCount].ticketId = 501 + ticketCount; // assign a unique Ticket ID starting at 501
    tickets[ticketCount].studentId = activeStudent->id;  // save this students ID with the ticket
    tickets[ticketCount].issue = issue;    // save the problem description
    tickets[ticketCount].status = "Open";    // set default status to Open
    tickets[ticketCount].repairCost = 0.0;   // start repair cost at 0

    cout << "Complaint submitted! Your Ticket ID is #" << tickets[ticketCount].ticketId << "\n";
    ticketCount++; // Incremeant total ticket count
}


void trackMyRequests(Student* activeStudent,    // function to sshow students leaves and tickets
                     Ticket tickets[], int ticketCount,
                     LeaveRequest leaves[], int leaveCount) {
    printBanner("MY LEAVES & REPAIR TICKETS");

    cout << "--- My Leave Applications ---\n";         // Print a heading banner
    bool hasLeaves = false;
    for (int i = 0; i < leaveCount; i++) {
        if (leaves[i].studentId == activeStudent->id) {   // checks if leave belongs to this student
            cout << "Leave #" << leaves[i].leaveId  // print Leave ID
                 << " | Days: " << leaves[i].days  // print number of days
                 << " | Reason: " << leaves[i].reason   // print reason
                 << " | Status: " << leaves[i].status << "\n";     // mark that we found at least one leave
            hasLeaves = true;
        }
    }
    if (!hasLeaves) {     // check for no leave requests found
        cout << "No leave applications found.\n";      // tell the student none were found
    }

    cout << "\n--- My Maintenance Complaints ---\n"; // print section header for maintenance tickets
    bool hasTickets = false;        // tracks whether any tickets were found
    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].studentId == activeStudent->id) {
            cout << "Ticket #" << tickets[i].ticketId     // print Ticket ID
                 << " | Issue: " << tickets[i].issue   // print Ticket issue
                 << " | Status: " << tickets[i].status << "\n";    // print Ticket status
            hasTickets = true;
        }
    }
    if (!hasTickets) {               // checks if no tickets were found
        cout << "No maintenance complaints found.\n";         // Tell the student none were found
    }
}


void runStudentPortal(Student* activeStudent,             // main menu loop for the Student Portal
                      Ticket tickets[], int& ticketCount,
                      LeaveRequest leaves[], int& leaveCount) {
    int choice = -1;
    do {                 // start loop that repeats until choice is 0
        printBanner("STUDENT PORTAL");       // print portal heading banner
        cout << "Welcome, " << activeStudent->name     // print welcome message with student name
             << " (Reg #: " << activeStudent->id << ")\n\n"; // Print student registration ID

             // print options
        cout << "1. View My Profile, Room & Pending Fines\n";
        cout << "2. Apply for Leave\n";
        cout << "3. Submit a Maintenance Complaint\n";
        cout << "4. Track My Leaves & Repair Tickets\n";
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        if (!(cin >> choice)) {    // check if user typed something that isn't a number
            clearBadInput();      // reset cin so it works again
            cout << "Invalid input. Enter a number (0-4).\n";   // show error message
            continue;
        }

        switch (choice) {   // calls function based on the users choice
            case 1:
                viewStudentProfile(activeStudent);
                break;
            case 2:
                applyForLeave(activeStudent, leaves, leaveCount);
                break;
            case 3:
                submitComplaint(activeStudent, tickets, ticketCount);
                break;
            case 4:
                trackMyRequests(activeStudent, tickets, ticketCount, leaves, leaveCount);
                break;
            case 0:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid option. Choose 0-4.\n";
        }
    } while (choice != 0);    //loop ending condition
}