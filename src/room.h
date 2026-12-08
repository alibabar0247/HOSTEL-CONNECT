#ifndef ROOM_H
#define ROOM_H

#include <string>
using namespace std;

const int FLOORS = 2;
const int ROOMS_PER_FLOOR = 5;
const int TOTAL_ROOMS = FLOORS * ROOMS_PER_FLOOR;   // rooms numbered 1 to 10

// rooms[floor][position] stores the RegNo of the student living there.
// An empty string "" means the room is vacant.
// Room number -> array position:  floor = (roomNo - 1) / 5,  position = (roomNo - 1) % 5

// Sets every room to vacant.
void initRooms(string rooms[FLOORS][ROOMS_PER_FLOOR]);

// Prints both floors, showing Vacant or the RegNo for each room.
void displayRoomMap(string rooms[FLOORS][ROOMS_PER_FLOOR]);

// Returns false if roomNo is not 1-10, the room is occupied,
// or this student already has a room.
bool allocateRoom(string rooms[FLOORS][ROOMS_PER_FLOOR], int roomNo, string regNo);

// Returns false if roomNo is not 1-10 or the room is already vacant.
bool vacateRoom(string rooms[FLOORS][ROOMS_PER_FLOOR], int roomNo);

// Returns the student's room number, or 0 if they have no room.
int roomOf(string rooms[FLOORS][ROOMS_PER_FLOOR], string regNo);

#endif
