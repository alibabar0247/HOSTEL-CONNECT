# HOSTEL-CONNECT: Features and Requirements

## Users
- **Student:** submits and tracks own complaints
- **IT / Maintenance Staff:** handles complaints, manages student accounts
- **Warden:** manages room allocation

## Features and requirements
Each requirement becomes one function (or a few) in the code.

### F1. Login
- Req 1: Show main menu and read the user's choice (switch)
- Req 2: Read RegNo and PIN, check with `loginStudent()`
- Req 3: Check hardcoded staff ID and PIN for IT (8888) and Warden (9999)
- Req 4: Wrong login returns to the main menu

### F2. Create student account (IT staff)
- Req 1: Read the new RegNo
- Req 2: Read a 4-digit PIN
- Req 3: Reject a duplicate RegNo or an invalid PIN (`createAccount()`)
- Req 4: Add to the students array
- Req 5: Save to `students.txt` (`saveStudents()`)

### F3. Room allocation (Warden)
- Req 1: Display the 2-floor room map (`displayRoomMap()`)
- Req 2: Read room number (1-10) and student RegNo
- Req 3: Check the student account exists (`findStudent()`)
- Req 4: Reject if the room is occupied or the student already has a room (`allocateRoom()`)
- Req 5: Vacate a room (`vacateRoom()`)
- Req 6: Save to `rooms.txt` (`saveRooms()`)

### F4. Submit and track complaints (Student)
- Req 1: Find the student's room automatically (`roomOf()`)
- Req 2: Read the issue (e.g. WiFi_Down)
- Req 3: Create a Pending ticket with an auto-generated ID (`submitTicket()`)
- Req 4: Save to `tickets.txt` (`saveTickets()`)
- Req 5: Show only this student's tickets with status (`showStudentTickets()`)

### F5. Handle complaints (IT staff)
- Req 1: Show all tickets and the pending count (`showAllTickets()`, `countPending()`)
- Req 2: Read ticket ID and repair cost
- Req 3: Reject an unknown or already resolved ticket (`resolveTicket()`)
- Req 4: Show total repair cost using recursion (`totalRepairCost()`)

### F6. Data saving
- Req 1: Load all files when the program starts (`load...()` functions)
- Req 2: Save after every change
- Req 3: Exit cleanly from the main menu

## What each user can do
| Action | Student | IT Staff | Warden |
|---|---|---|---|
| Submit a complaint | Yes | No | No |
| See own complaints | Yes | No | No |
| See all complaints | No | Yes | No |
| Resolve complaints, see repair cost | No | Yes | No |
| Create student accounts | No | Yes | No |
| View room map, allocate or vacate rooms | No | No | Yes |

## Course concepts used
| Concept | Where |
|---|---|
| Single arrays | `Student students[]`, `Ticket tickets[]` |
| Multidimensional array | `string rooms[FLOORS][ROOMS_PER_FLOOR]` |
| Functions with arrays | Almost every function in student, room, ticket, storage |
| Pointers | `findStudent()` returns a `Student*` |
| Pass by reference | `int &count` in `createAccount()`, `submitTicket()`, `load...()` |
| Pass by value | `regNo`, `pin`, `roomNo`, `id` parameters |
| Recursion | `totalRepairCost()` |
| File handling | `storage.cpp` (`ifstream` and `ofstream`) |
| if / switch / loops | Menus in `main.cpp`, searching and validation |
