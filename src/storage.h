#ifndef STORAGE_H
#define STORAGE_H

#include "student.h"
#include "room.h"
#include "ticket.h"

// File formats (one record per line, fields separated by '|'):
//
// data/students.txt  ->  regNo|pin
//                        2026001|1234
//
// data/rooms.txt     ->  roomNo|regNo      ("-" means vacant)
//                        1|2026001
//                        2|-
//
// data/tickets.txt   ->  id|regNo|roomNo|issue|resolved|repairCost
//                        1|2026001|1|WiFi_Down|0|0
//
// If a file does not exist yet, load gives empty data (no crash).
// Call the save function after EVERY change, not only on exit.

void loadStudents(Student students[], int &count);
void saveStudents(Student students[], int count);

void loadRooms(string rooms[FLOORS][ROOMS_PER_FLOOR]);
void saveRooms(string rooms[FLOORS][ROOMS_PER_FLOOR]);

void loadTickets(Ticket tickets[], int &count);
void saveTickets(Ticket tickets[], int count);

#endif
