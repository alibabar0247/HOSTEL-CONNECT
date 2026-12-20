#ifndef STUDENT_H         // Check if STUDENT_H is defined or not
#define STUDENT_H         // // Define STUDENT_H so this file isn't included twice

#include "config.h"          // Includes helper functions from config.h


void runStudentPortal(Student* activeStudent,   // Declare main menu function for the Student Portal
                      Ticket tickets[], int& ticketCount,    // Tickets array
                      LeaveRequest leaves[], int& leaveCount);     // Leaves array

#endif      //ends headerfile