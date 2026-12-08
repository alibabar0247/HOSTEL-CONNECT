#ifndef TICKET_H
#define TICKET_H

#include <string>
using namespace std;

const int MAX_TICKETS = 200;

struct Ticket {
    int id;             // auto-generated, never typed by the user
    string regNo;       // who submitted it
    int roomNo;         // student's room, 0 if none
    string issue;       // e.g. WiFi_Down (must not contain '|')
    bool resolved;      // false = Pending, true = Resolved
    double repairCost;  // Rs, 0 until resolved
};

// Creates a Pending ticket and returns its new ID (tickets are never deleted,
// so the new ID can simply be count + 1). Returns 0 if the array is full.
// count is passed BY REFERENCE.
int submitTicket(Ticket tickets[], int &count, string regNo, int roomNo, string issue);

// Student view: prints ONLY this student's tickets.
void showStudentTickets(Ticket tickets[], int count, string regNo);

// IT view: prints every ticket.
void showAllTickets(Ticket tickets[], int count);

int countPending(Ticket tickets[], int count);

// Returns false if the ID doesn't exist or is already resolved.
bool resolveTicket(Ticket tickets[], int count, int id, double repairCost);

// TIP: write this one using RECURSION
// (total of the last ticket + total of the first count-1 tickets).
double totalRepairCost(Ticket tickets[], int count);

#endif
