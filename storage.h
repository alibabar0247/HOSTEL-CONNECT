#ifndef STORAGE_H      // Check if STORAGE_H is defined or not
#define STORAGE_H      // Define STORAGE_H so this file is not included twice

#include "config.h"        // Include data and file names from config.h


void loadSystemData(int roomGrid[][ROOMS_PER_FLOOR],             // Declare function to load data from files
                    Student students[], int& studentCount,     // Array of students
                    Ticket tickets[], int& ticketCount,      // Array of tickets
                    LeaveRequest leaves[], int& leaveCount);   // Array of leave requests

void saveSystemData(int roomGrid[][ROOMS_PER_FLOOR],      // Declare function to save data to files
                    Student students[], int studentCount,     // Array of students and its count (read-only)
                    Ticket tickets[], int ticketCount,         // Array of tickets and its count (read-only)
                    LeaveRequest leaves[], int leaveCount);     // Array of leave requests and its count (read-only)

#endif    // end of header file