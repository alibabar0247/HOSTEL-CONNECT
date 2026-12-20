#include "maintenance.h"

// Simple recursive helper to count how many tickets have been "Resolved"
int countResolvedRecursive(Ticket tickets[], int index, int ticketCount) {
    if (index >= ticketCount) {
        return 0; // Base case: checked all tickets
    }
    int isResolved = (tickets[index].status == "Resolved") ? 1 : 0;
    return isResolved + countResolvedRecursive(tickets, index + 1, ticketCount);
}

void runMaintenancePortal(Ticket tickets[], int ticketCount) {
    int choice = -1; //Initialize menu choice

    do { //Repeat menu until logout
        printBanner("MAINTENANCE STAFF PORTAL");
        cout << "1. View All Complaint Tickets\n";
        cout << "2. Update Ticket Status & Repair Cost\n";
        cout << "3. Filter Tickets by Status\n";
        cout << "4. Maintenance Cost & Job Summary\n";
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        if (!(cin >> choice)) { //Validate user input
            clearBadInput();
            cout << "Invalid input. Please enter a number (0-4).\n";
            continue;
        }

        switch (choice) { //Execute selected menu option
            case 1: {
                // Option 1: View all tickets
                printBanner("ALL COMPLAINT TICKETS");
                if (ticketCount == 0) {
                    cout << "No maintenance tickets found.\n";
                } else {
                    for (int i = 0; i < ticketCount; i++) { //Traverse array to display tickets
                        cout << "Ticket ID : " << tickets[i].ticketId << "\n";
                        cout << "Student ID: " << tickets[i].studentId << "\n";
                        cout << "Issue     : " << tickets[i].issue << "\n";
                        cout << "Status    : " << tickets[i].status << "\n";
                        cout << "Cost (PKR): " << tickets[i].repairCost << "\n";
                        cout << "----------------------------------------\n";
                    }
                }
                break;
            }

            case 2: {
                // Option 2: Update status and repair cost
                printBanner("UPDATE TICKET STATUS & COST");
                if (ticketCount == 0) {
                    cout << "No tickets available to update.\n";
                    break;
                }

                int searchId;
                cout << "Enter Ticket ID to update: ";
                if (!(cin >> searchId)) {
                    clearBadInput();
                    cout << "Invalid Ticket ID.\n";
                    break;
                }

                int foundIndex = -1; //Initialize ticket search index
                for (int i = 0; i < ticketCount; i++) {
                    if (tickets[i].ticketId == searchId) { //Search ticket by its ID
                        foundIndex = i;
                        break;
                    }
                }

                if (foundIndex == -1) {
                    cout << "Ticket ID " << searchId << " not found.\n";
                } else {
                    cout << "Current Issue : " << tickets[foundIndex].issue << "\n";
                    cout << "Current Status: " << tickets[foundIndex].status << "\n\n";

                    int statusChoice;
                    cout << "Select New Status (1 = In-Progress, 2 = Resolved): ";
                    if (!(cin >> statusChoice) || (statusChoice != 1 && statusChoice != 2)) {
                        clearBadInput();
                        cout << "Invalid status choice.\n";
                        break;
                    }

                    if (statusChoice == 1) { //Assign selected ticket status
                        tickets[foundIndex].status = "In-Progress";
                    } else {
                        tickets[foundIndex].status = "Resolved";
                    }

                    double cost;
                    cout << "Enter Repair Cost in PKR (e.g., 500): ";
                    if (!(cin >> cost) || cost < 0) {
                        clearBadInput();
                        cout << "Invalid cost entered.\n";
                        break;
                    }

                    tickets[foundIndex].repairCost = cost; //Update repair cost
                    cout << "Ticket #" << searchId << " updated successfully!\n";
                }
                break;
            }

            case 3: {
                // Option 3: Filter tickets by status
                printBanner("FILTER TICKETS BY STATUS");
                if (ticketCount == 0) {
                    cout << "No maintenance tickets found.\n";
                    break;
                }

                int filterChoice;
                cout << "1. Open\n";
                cout << "2. In-Progress\n";
                cout << "3. Resolved\n";
                cout << "Choose status to view: ";

                if (!(cin >> filterChoice) || filterChoice < 1 || filterChoice > 3) {
                    clearBadInput();
                    cout << "Invalid choice.\n";
                    break;
                }

                string targetStatus = "Open"; //Set default filter status
                if (filterChoice == 2) targetStatus = "In-Progress";
                if (filterChoice == 3) targetStatus = "Resolved";

                int matchCount = 0; //Initialize matching ticket counter
                cout << "\n--- Tickets with Status: " << targetStatus << " ---\n";
                for (int i = 0; i < ticketCount; i++) {
                    if (tickets[i].status == targetStatus) {
                        cout << "Ticket #" << tickets[i].ticketId
                             << " | Student: " << tickets[i].studentId
                             << " | Issue: " << tickets[i].issue
                             << " | Cost: Rs. " << tickets[i].repairCost << "\n";
                        matchCount++;
                    }
                }

                if (matchCount == 0) {
                    cout << "No tickets found with status '" << targetStatus << "'.\n";
                }
                break;
            }

            case 4: {
                // Option 4: Expense & Job Summary Report
                printBanner("MAINTENANCE SUMMARY REPORT");
                int openCount = 0;
                int inProgressCount = 0;
                double totalCost = 0.0; //Initialize total expense

                for (int i = 0; i < ticketCount; i++) {
                    if (tickets[i].status == "Open") {
                        openCount++;
                    } else if (tickets[i].status == "In-Progress") {
                        inProgressCount++;
                    }
                    totalCost += tickets[i].repairCost; //Calculate total repair expense
                }

                int resolvedCount = countResolvedRecursive(tickets, 0, ticketCount);

                cout << "Total Tickets Logged : " << ticketCount << "\n";
                cout << "Open Tickets         : " << openCount << "\n";
                cout << "In-Progress Tickets  : " << inProgressCount << "\n";
                cout << "Resolved : " << resolvedCount << "\n";
                cout << "Total Repair Expense : Rs. " << totalCost << "\n";
                break;
            }

            case 0:
                cout << "Logging out of Maintenance Staff Portal...\n";
                break;

            default:
                cout << "Invalid selection. Please choose 0-4.\n";
        }
    } while (choice != 0); //Continue menu until logout
}