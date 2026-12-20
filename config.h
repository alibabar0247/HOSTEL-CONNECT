#ifndef CONFIG_H
#define CONFIG_H

#include <iostream>
#include <string>

using namespace std;

// hostel size and max array limits (2 floors, 5 single rooms each)
const int FLOORS = 2;
const int ROOMS_PER_FLOOR = 5;
const int MAX_STUDENTS = 10;
const int MAX_TICKETS = 20;
const int MAX_LEAVES = 20;

// default logins for warden and maintenance staff
const string WARDEN_USER = "warden";
const string WARDEN_PASS = "admin123";
const string MAINT_USER  = "maint";
const string MAINT_PASS  = "fix123";

// txt file names for saving data
const string ROOMS_FILE    = "rooms.txt";
const string STUDENTS_FILE = "students.txt";
const string TICKETS_FILE  = "tickets.txt";
const string LEAVES_FILE   = "leaves.txt";

// student record structure
struct Student {
    int id;             // registration number
    string name;
    string password;
    int floor;          // starts from 0 (-1 means no room yet)
    int room;           // starts from 0 (-1 means no room yet)
    double dues;        // pending fine amount
    string fineReason;
};

// leave request structure
struct LeaveRequest {
    int leaveId;
    int studentId;
    string reason;
    int days;
    string status;      // Pending, Approved or Rejected
};

// maintenance complaint structure
struct Ticket {
    int ticketId;
    int studentId;
    string issue;
    string status;      // Open, In-Progress or Resolved
    double repairCost;  // cost added by maintenance staff
};

// helper functions made in utils.cpp
void printBanner(string title);
int countEmptyRoomsRecursive(int grid[][ROOMS_PER_FLOOR], int floor, int room);
Student* findStudentById(Student students[], int count, int targetId);
void clearBadInput();

#endif