# HOSTEL-CONNECT

A console-based Hostel Room Allocation & Network Complaints system
written in C++ for the CS101 (Computing & AI) semester project at GIKI.

## Features
- **Student:** submit a network or room complaint, check own complaint status
- **IT Staff:** view all complaints, resolve tickets with repair cost, view total repair cost, create student accounts
- **Warden:** view the room map (1 hostel, 10 rooms), allocate or vacate rooms
- All data is saved to text files

## How to Compile and Run
g++ main.cpp student.cpp room.cpp ticket.cpp storage.cpp -o hostel
./hostel

## Project Structure
- main.cpp: main menu and logins
- student / room / ticket: one module per feature
- storage: loads and saves data files
- docs/: flowchart

## Team
- Ahmad Hassaan
- Ahmad Mustafa Khan
- Ali Babar
- Hamza Hanan
