#include "storage.h"    // includes header file
#include <fstream>      // Include tool for reading and writing files


void loadSystemData(int roomGrid[][ROOMS_PER_FLOOR],   // declares function to load all data from .txt files
                    Student students[], int& studentCount,    // Students array
                    Ticket tickets[], int& ticketCount,       // Tickets array
                    LeaveRequest leaves[], int& leaveCount) {      // Leaves array

    
    ifstream roomFile(ROOMS_FILE);   // Open the rooms file for reading
    if (roomFile.is_open()) {             // Check if the file opened properly
        for (int f = 0; f < FLOORS; f++) {              // Loop through each floor
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {     // Loop through each room on floor
                roomFile >> roomGrid[f][r];        // Read one number from the file into the room slot
            }
        }
        roomFile.close();      // Close the rooms file
    } else {
                             // If the file doesn't exist and is runningb first time 
        for (int f = 0; f < FLOORS; f++) {              // Loop through each floor
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {        // Loop through each room on that floor
                roomGrid[f][r] = 0;    // Set the room to vacant
            }
        }
    }

   
    studentCount = 0;
    ifstream studentFile(STUDENTS_FILE);               // Open the students file for reading
    if (studentFile.is_open()) {               // Check if the file opened properly
        if (studentFile >> studentCount) {
            studentFile.ignore(); // Move to the next line
            for (int i = 0; i < studentCount && i < MAX_STUDENTS; i++) {  // Read the total number of students
                studentFile >> students[i].id;     // Read student ID
                studentFile.ignore();
                getline(studentFile, students[i].name);   // reads full name
                getline(studentFile, students[i].password);     // reads password
                studentFile >> students[i].floor >> students[i].room >> students[i].dues;   // reads floor room and dues
                studentFile.ignore();
                getline(studentFile, students[i].fineReason);    // reads fine reason
            }
        }
        studentFile.close();      // close the students file
    }


    ticketCount = 0;
    ifstream ticketFile(TICKETS_FILE);      // open tickets file for reading
    if (ticketFile.is_open()) {    // checks if  file opened properly
        if (ticketFile >> ticketCount) {
            ticketFile.ignore();
            for (int i = 0; i < ticketCount && i < MAX_TICKETS; i++) {    // loops through each saved ticket
                ticketFile >> tickets[i].ticketId >> tickets[i].studentId >> tickets[i].repairCost;  
                // reads ticket ID student ID and repair cost
                ticketFile.ignore();
                getline(ticketFile, tickets[i].issue);   // reads issue description
                getline(ticketFile, tickets[i].status);  // reads ticket status
            }
        }
        ticketFile.close();  // close file
    }


    leaveCount = 0;
    ifstream leaveFile(LEAVES_FILE); // open leaves file for reading
    if (leaveFile.is_open()) {
        if (leaveFile >> leaveCount) {   // Read the total number of leave requests
            leaveFile.ignore();
            for (int i = 0; i < leaveCount && i < MAX_LEAVES; i++) {
                leaveFile >> leaves[i].leaveId >> leaves[i].studentId >> leaves[i].days;
                // reads leave ID student ID and number of days
                leaveFile.ignore();
                getline(leaveFile, leaves[i].reason); // reads leave reason
                getline(leaveFile, leaves[i].status);  // reads leave status
            }
        }
        leaveFile.close();  //close file
    }
}


void saveSystemData(int roomGrid[][ROOMS_PER_FLOOR],
                    Student students[], int studentCount,
                    Ticket tickets[], int ticketCount,
                    LeaveRequest leaves[], int leaveCount) {

    // 1. Save 2D Room Grid
    ofstream roomFile(ROOMS_FILE);    // open or create the rooms file for writing
    if (roomFile.is_open()) {
        for (int f = 0; f < FLOORS; f++) {            // loop through each floor
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {      // loop through each room
                roomFile << roomGrid[f][r] << " ";       // write the rooms value and add space
            }
            roomFile << "\n";             // Start a new line after each floor
        }
        roomFile.close();             // Close and save the rooms file
    }

    
    ofstream studentFile(STUDENTS_FILE);   // Open students file for writing
    if (studentFile.is_open()) {
        studentFile << studentCount << "\n";
        for (int i = 0; i < studentCount; i++) {
            studentFile << students[i].id << "\n";   // Write student ID
            studentFile << students[i].name << "\n";     // Write student name
            studentFile << students[i].password << "\n";  // Write student password
            studentFile << students[i].floor << " "        // Write student floor
                        << students[i].room << " "             // Write student room
                        << students[i].dues << "\n";      // Write student dues
            studentFile << students[i].fineReason << "\n";      // Write student fine reason
        }
        studentFile.close();    // close file
    }

    
    ofstream ticketFile(TICKETS_FILE);   // Open tickets file for writing
    if (ticketFile.is_open()) {
        ticketFile << ticketCount << "\n";
        for (int i = 0; i < ticketCount; i++) {
            ticketFile << tickets[i].ticketId << " "   // Write ticket ID 
                       << tickets[i].studentId << " "    // Write student ID
                       << tickets[i].repairCost << "\n";   // Write repaircost
            ticketFile << tickets[i].issue << "\n";       // write issue
            ticketFile << tickets[i].status << "\n";            // write status
        }
        ticketFile.close();              // close file
    }

    
    ofstream leaveFile(LEAVES_FILE);    // Open leaves file for writing
    if (leaveFile.is_open()) {
        leaveFile << leaveCount << "\n";
        for (int i = 0; i < leaveCount; i++) {
            leaveFile << leaves[i].leaveId << " "    //write leave ID
                       << leaves[i].studentId << " "   //write student ID
                       << leaves[i].days << "\n";        //write days
            leaveFile << leaves[i].reason << "\n";        // write reason
            leaveFile << leaves[i].status << "\n";    // status
        }
        leaveFile.close();          // close file
    }
}