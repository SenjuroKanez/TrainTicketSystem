#include "TrainTicketSystem.h"
#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <limits>
#include <iomanip>
#include <sstream>
using namespace std;

void TrainTicketSystem::run() {
    system("color 0F");
    srand(static_cast<unsigned>(time(nullptr)));
    
    console.drawTitle();
    console.drawShadowBox(20, 10, 70, 15, 9);
    
    console.setColor(14);
    console.gotoxy(38, 12);
    cout << "WELCOME TO TRAIN TICKET SYSTEM";
    
    console.setColor(10);
    console.gotoxy(40, 16);
    cout << "Secure & Efficient Ticket Booking";
    console.gotoxy(35, 18);
    cout << "Book, Manage, and Cancel Train Tickets";
    console.gotoxy(38, 20);
    cout << "With Real-time Updates & History";
    
    console.pressAnyKey();
    
    if (login()) {
        mainMenu();
    } else {
        console.showLoading("Authentication Failed. Exiting");
    }
}

bool TrainTicketSystem::login() {
    string username, password;
    int attempts = 0;
    char ch;
    
    while (attempts < 3) {
        console.drawTitle();
        console.drawShadowBox(30, 14, 60, 10, 9);
        
        console.setColor(14);
        console.gotoxy(50, 15);
        cout << "LOGIN PORTAL";
        
        console.gotoxy(35, 18);
        cout << "Username: ";
        console.setColor(7);
        
        username = "";
        char c;
        while ((c = _getch()) != '\r') {
            if (c == 8) {
                if (!username.empty()) {
                    username.pop_back();
                    cout << "\b \b";
                }
            } else if (isprint(c)) {
                username += c;
                cout << c;
            }
        }
        
        console.setColor(14);
        console.gotoxy(35, 20);
        cout << "Password: ";
        console.setColor(7);
        
        password = "";
        while ((ch = _getch()) != '\r') {
            if (ch == 8) {
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b";
                }
            } else if (isprint(ch)) {
                password += ch;
                cout << "*";
            }
        }
        
        if (username == "Mohsin" && password == "123") {
            currentUser = username;
            console.showLoading("Login Successful");
            manager.pushHistory(0, "User logged in");
            return true;
        } else {
            attempts++;
            console.gotoxy(37, 22);
            console.showMessage("Invalid Credentials!", 1);
            console.gotoxy(37, 23);
            console.setColor(14);
            cout << "Attempts remaining: " << (3 - attempts);
            console.setColor(7);
            if (attempts < 3) {
                Sleep(1500);
            }
        }
    }
    
    console.gotoxy(35, 22);
    console.showMessage("Maximum attempts exceeded!", 1);
    Sleep(2000);
    return false;
}

void TrainTicketSystem::displayUserTicketStatus() {
    int userTickets = manager.getUserTicketCount(currentUser);
    int remaining = 5 - userTickets;
    
    console.gotoxy(20, 9);
    console.setColor(14);
    cout << "User: " << currentUser;
    console.gotoxy(40, 9);
    cout << "Tickets Booked: " << userTickets << "/5";
    console.gotoxy(65, 9);
    if (remaining > 0) {
        console.setColor(10);
        cout << "Remaining: " << remaining;
    } else {
        console.setColor(12);
        cout << "LIMIT REACHED";
    }
    console.setColor(7);
}

void TrainTicketSystem::mainMenu() {
    int choice;
    
    while (true) {
        console.drawTitle();
        console.drawFilledBox(15, 10, 90, 3, 1, 11);
        displayUserTicketStatus();
        
        console.gotoxy(75, 11);
        console.setColor(14);
        cout << "Ticket Counter: " << manager.getTicketCounter();
        
        console.drawShadowBox(25, 14, 70, 16, 9);
        console.drawMenuHeader("MAIN MENU", '*');
        
        console.setColor(10);
        console.gotoxy(30, 17);
        cout << "1.  Reserve A Ticket";
        console.gotoxy(30, 18);
        cout << "2.  View All Available Trains";
        console.gotoxy(30, 19);
        cout << "3.  View Confirmed Tickets";
        console.gotoxy(30, 20);
        cout << "4.  View Waiting List";
        console.gotoxy(30, 21);
        cout << "5.  Cancel Reservation";
        console.gotoxy(30, 22);
        cout << "6.  View Transaction History";
        console.gotoxy(30, 23);
        cout << "7.  Undo Last Action";
        console.gotoxy(30, 24);
        cout << "8.  Exit System";
        
        console.gotoxy(30, 26);
        console.setColor(14);
        cout << "Enter your choice [1-8]: ";
        console.setColor(7);
        
        if (!(cin >> choice) || choice < 1 || choice > 8) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            console.gotoxy(30, 28);
            console.showMessage("Invalid input! Please enter 1-8", 1);
            Sleep(1500);
            continue;
        }
        cin.ignore();
        
        switch (choice) {
            case 1: reservation(); break;
            case 2: viewAllTrains(); console.pressAnyKey(); break;
            case 3: viewConfirmedTickets(); break;
            case 4: viewWaitingList(); break;
            case 5: cancelReservation(); break;
            case 6: viewTransactionHistory(); break;
            case 7: undoLastTransaction(); break;
            case 8:
                manager.pushHistory(1, "User logged out");
                console.showLoading("Logging out");
                console.drawTitle();
                console.gotoxy(40, 18);
                console.setColor(10);
                cout << "Thank you for using our system!";
                console.gotoxy(43, 20);
                cout << "Have a great journey!";
                console.pressAnyKey();
                return;
        }
    }
}

void TrainTicketSystem::reservation() {
    Passenger p;
    char confirm;
    
    if (!manager.canUserBookMoreTickets(currentUser)) {
        console.drawTitle();
        console.drawShadowBox(20, 14, 80, 10, 12);
        console.drawMenuHeader("TICKET LIMIT REACHED", 'X');
        
        console.gotoxy(28, 19);
        console.setColor(14);
        cout << "You have reached your ticket limit!";
        console.gotoxy(30, 20);
        cout << "Maximum tickets per user: 5";
        console.gotoxy(28, 21);
        cout << "Please cancel some tickets to book new ones.";
        
        console.pressAnyKey();
        return;
    }
    
    console.drawTitle();
    console.drawShadowBox(15, 11, 90, 18, 11);
    console.drawMenuHeader("TICKET RESERVATION", 'R');
    
    console.gotoxy(20, 16);
    console.setColor(14);
    cout << "Tickets booked: " << manager.getUserTicketCount(currentUser) << "/5";
    
    console.setColor(14);
    console.gotoxy(20, 18);
    cout << "Passenger Name: ";
    console.setColor(7);
    getline(cin, p.name);
    
    console.setColor(14);
    console.gotoxy(20, 20);
    cout << "Number of Seats (1-10): ";
    console.setColor(7);
    
    while (!(cin >> p.num_of_seats) || p.num_of_seats < 1 || p.num_of_seats > 10) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        console.gotoxy(20, 22);
        console.showMessage("Invalid! Enter 1-10 seats", 1);
        console.gotoxy(20, 20);
        cout << "Number of Seats (1-10):     ";
        console.gotoxy(44, 20);
    }
    cin.ignore();
    
    console.gotoxy(20, 22);
    console.setColor(10);
    cout << "Press ENTER to view available trains...";
    _getch();
    
    viewAllTrains();
    
    console.gotoxy(10, 32);
    console.setColor(14);
    cout << "Enter Train Number [1001-1010]: ";
    console.setColor(7);
    
    while (!(cin >> p.train_num) || p.train_num < 1001 || p.train_num > 1010) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        console.gotoxy(10, 33);
        console.showMessage("Invalid train! Enter 1001-1010", 1);
        console.gotoxy(43, 32);
        cout << "    ";
        console.gotoxy(43, 32);
    }
    cin.ignore();
    
    p.charges = calculateCharges(p.train_num, p.num_of_seats);
    generateRandomBogieAndSeat(p.bogie_num, p.seat_num);
    p.ticket_id = manager.getTicketCounter();
    manager.incrementTicketCounter();
    p.username = currentUser;
    
    printTicket(p);
    
    console.gotoxy(35, 28);
    console.setColor(14);
    cout << "Confirm booking? (Y/N): ";
    console.setColor(7);
    cin >> confirm;
    cin.ignore();
    
    if (confirm == 'y' || confirm == 'Y') {
        int currentSeats = manager.countSeatsForTrain(p.train_num);
        
        if (currentSeats + p.num_of_seats <= 50) {
            if (manager.canUserBookMoreTickets(currentUser)) {
                manager.addConfirmedTicket(p);
                manager.incrementUserTicketCount(currentUser);
                manager.pushHistory(2, p.ticket_id, p, "Booked Ticket #");
                console.gotoxy(32, 29);
                console.showMessage("RESERVATION CONFIRMED!", 0);
                console.gotoxy(35, 30);
                console.setColor(11);
                cout << "Ticket ID: " << p.ticket_id;
                console.gotoxy(32, 31);
                console.setColor(14);
                cout << "Your tickets: " << manager.getUserTicketCount(currentUser) << "/5";
            } else {
                console.gotoxy(30, 29);
                console.showMessage("Ticket limit reached! Cannot book more.", 1);
            }
        } else {
            if (manager.canUserBookMoreTickets(currentUser)) {
                manager.enqueueWaiting(p);
                manager.incrementUserTicketCount(currentUser);
                manager.pushHistory(3, p.ticket_id, p, "Added to Waiting #");
                console.gotoxy(30, 29);
                console.showMessage("Train at Full Capacity!", 2);
                console.gotoxy(32, 30);
                console.setColor(14);
                cout << "Added to Waiting List";
                console.gotoxy(35, 31);
                cout << "Ticket ID: " << p.ticket_id;
                console.gotoxy(32, 32);
                cout << "Your tickets: " << manager.getUserTicketCount(currentUser) << "/5";
            } else {
                console.gotoxy(30, 29);
                console.showMessage("Ticket limit reached! Cannot join waiting list.", 1);
            }
        }
    } else {
        console.gotoxy(35, 29);
        console.showMessage("Reservation Cancelled", 2);
    }
    
    console.setColor(7);
    console.pressAnyKey();
}

void TrainTicketSystem::viewAllTrains() {
    console.drawTitle();
    console.drawFilledBox(5, 11, 110, 3, 1, 11);
    console.setColor(14);
    console.gotoxy(47, 12);
    cout << "AVAILABLE TRAINS";
    
    console.drawShadowBox(3, 15, 114, 13, 10);
    
    console.setColor(11);
    console.gotoxy(5, 16);
    cout << "Train  Name                    Route                      Fare     Time      Seats";
    console.setColor(14);
    console.gotoxy(5, 17);
    cout << "------------------------------------------------------------------------------------";
    
    console.setColor(7);
    console.gotoxy(5, 18);
    cout << "1001   Blue Lines Express      Karachi -> Lahore          Rs.5000  09:00 AM  42/50";
    console.gotoxy(5, 19);
    cout << "1002   Blue Lines Express      Lahore -> Karachi          Rs.5000  12:00 PM  48/50";
    console.gotoxy(5, 20);
    cout << "1003   City Express            Lahore -> Islamabad        Rs.4500  08:00 AM  35/50";
    console.gotoxy(5, 21);
    cout << "1004   City Express            Islamabad -> Lahore        Rs.4500  11:00 AM  41/50";
    console.gotoxy(5, 22);
    cout << "1005   Peshawar Express        Peshawar -> Lahore         Rs.4000  07:00 AM  28/50";
    console.gotoxy(5, 23);
    cout << "1006   Peshawar Express        Lahore -> Peshawar         Rs.4000  09:30 AM  33/50";
    console.gotoxy(5, 24);
    cout << "1007   Lala Musa Express       Lala Musa -> Sargodha      Rs.3500  01:00 PM  47/50";
    console.gotoxy(5, 25);
    cout << "1008   Lala Musa Express       Sargodha -> Lala Musa      Rs.3500  04:00 PM  39/50";
    console.gotoxy(5, 26);
    cout << "1009   Meteor Express          Peshawar -> Karachi        Rs.6000  03:35 PM  22/50";
    console.gotoxy(5, 27);
    cout << "1010   Meteor Express          Karachi -> Peshawar        Rs.6000  04:15 PM  31/50";
    
    console.setColor(7);
}

void TrainTicketSystem::viewConfirmedTickets() {
    console.drawTitle();
    console.drawFilledBox(5, 11, 110, 3, 2, 10);
    console.setColor(14);
    console.gotoxy(40, 12);
    cout << "CONFIRMED TICKETS";
    
    if (manager.getConfirmedHead() == nullptr) {
        console.gotoxy(42, 20);
        console.showMessage("No confirmed tickets found!", 2);
        console.pressAnyKey();
        return;
    }
    
    console.drawShadowBox(3, 15, 114, 13, 11);
    
    console.setColor(11);
    console.gotoxy(5, 16);
    cout << "No. Ticket ID  Name              User      Train  Seats  Bogie/Seat  Charges";
    console.setColor(14);
    console.gotoxy(5, 17);
    cout << "------------------------------------------------------------------------------";
    
    TicketNode* temp = manager.getConfirmedHead();
    int yPos = 18;
    int count = 1;
    
    console.setColor(7);
    while (temp != nullptr && yPos < 28) {
        console.gotoxy(5, yPos++);
        cout << left << setw(4) << count++
             << setw(11) << temp->data.ticket_id
             << setw(18) << temp->data.name
             << setw(10) << temp->data.username
             << setw(7) << temp->data.train_num
             << setw(7) << temp->data.num_of_seats
             << setw(3) << temp->data.bogie_num << "/" 
             << left << setw(8) << temp->data.seat_num
             << "Rs." << temp->data.charges;
        temp = temp->next;
    }
    
    console.pressAnyKey();
}

void TrainTicketSystem::viewWaitingList() {
    console.drawTitle();
    console.drawFilledBox(5, 11, 110, 3, 6, 14);
    console.setColor(0);
    console.gotoxy(42, 12);
    cout << "WAITING LIST";
    
    if (manager.getWaitingFront() == nullptr) {
        console.gotoxy(44, 20);
        console.setColor(14);
        console.showMessage("No passengers in waiting list!", 2);
        console.setColor(7);
        console.pressAnyKey();
        return;
    }
    
    console.drawShadowBox(3, 15, 114, 13, 14);
    
    console.setColor(11);
    console.gotoxy(5, 16);
    cout << "Pos  Ticket ID  Name                User      Train  Seats  Charges";
    console.setColor(14);
    console.gotoxy(5, 17);
    cout << "---------------------------------------------------------------------";
    
    QueueNode* temp = manager.getWaitingFront();
    int yPos = 18;
    int position = 1;
    
    console.setColor(7);
    while (temp != nullptr && yPos < 28) {
        console.gotoxy(5, yPos++);
        cout << left << setw(5) << position++
             << setw(11) << temp->data.ticket_id
             << setw(20) << temp->data.name
             << setw(10) << temp->data.username
             << setw(7) << temp->data.train_num
             << setw(7) << temp->data.num_of_seats
             << "Rs." << temp->data.charges;
        temp = temp->next;
    }
    
    console.pressAnyKey();
}

void TrainTicketSystem::viewTransactionHistory() {
    console.drawTitle();
    console.drawFilledBox(5, 11, 110, 3, 5, 13);
    console.setColor(14);
    console.gotoxy(38, 12);
    cout << "TRANSACTION HISTORY";
    
    if (manager.getHistoryTop() == nullptr) {
        console.gotoxy(42, 20);
        console.showMessage("No transaction history available!", 2);
        console.pressAnyKey();
        return;
    }
    
    console.drawShadowBox(10, 15, 100, 13, 13);
    
    console.setColor(11);
    console.gotoxy(15, 16);
    cout << "Recent Transactions (Most Recent First):";
    
    HistoryNode* temp = manager.getHistoryTop();
    int yPos = 18;
    int count = 1;
    
    console.setColor(7);
    while (temp != nullptr && yPos < 28) {
        console.gotoxy(15, yPos++);
        cout << count++ << ". " << temp->description;
        temp = temp->next;
    }
    
    console.pressAnyKey();
}

void TrainTicketSystem::cancelReservation() {
    int ticket_id;
    
    console.drawTitle();
    console.drawShadowBox(20, 14, 80, 14, 12);
    console.drawMenuHeader("CANCEL RESERVATION", 'X');
    
    console.setColor(14);
    console.gotoxy(25, 19);
    cout << "Enter Ticket ID to Cancel: ";
    console.setColor(7);
    
    if (!(cin >> ticket_id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        console.gotoxy(25, 21);
        console.showMessage("Invalid Ticket ID!", 1);
        console.pressAnyKey();
        return;
    }
    cin.ignore();
    
    TicketNode* ticketNode = manager.findTicketById(ticket_id);
    
    if (ticketNode != nullptr) {
        if (ticketNode->data.username != currentUser) {
            console.gotoxy(25, 21);
            console.showMessage("You can only cancel your own tickets!", 1);
            console.pressAnyKey();
            return;
        }
        
        Passenger cancelled = manager.removeConfirmedTicketData(ticket_id);
        manager.decrementUserTicketCount(cancelled.username);
        manager.pushHistory(4, ticket_id, cancelled, "Cancelled Ticket #");
        
        console.gotoxy(28, 21);
        console.showMessage("TICKET CANCELLED SUCCESSFULLY!", 0);
        console.gotoxy(30, 22);
        console.setColor(14);
        cout << "User " << cancelled.username << " now has " << manager.getUserTicketCount(cancelled.username) 
             << "/5 tickets";
        
        int availableSeats = 50 - manager.countSeatsForTrain(cancelled.train_num);
        int promotedCount = 0;
        int firstPromotedID = -1;
        
        while (!manager.isWaitingQueueEmpty() && availableSeats > 0) {
            QueueNode* temp = manager.getWaitingFront();
            QueueNode* prev = nullptr;
            bool found = false;
            
            while (temp != nullptr) {
                if (temp->data.train_num == cancelled.train_num &&
                    temp->data.num_of_seats <= availableSeats) {
                    
                    Passenger promoted;
                    if (prev == nullptr) {
                        promoted = manager.dequeueWaiting();
                    } else {
                        promoted = temp->data;
                        prev->next = temp->next;
                        delete temp;
                    }
                    
                    if (promotedCount == 0) firstPromotedID = promoted.ticket_id;
                    manager.addConfirmedTicket(promoted);
                    manager.pushHistory(5, promoted.ticket_id, promoted, "Promoted Ticket #");
                    
                    availableSeats -= promoted.num_of_seats;
                    promotedCount++;
                    found = true;
                    break;
                }
                prev = temp;
                temp = temp->next;
            }
            
            if (!found) break;
        }
        
        if (promotedCount > 0) {
            console.gotoxy(23, 24);
            console.setColor(10);
            cout << "V " << promotedCount << " passenger(s) promoted from waiting list!";
            console.gotoxy(28, 25);
            cout << "First promoted: Ticket #" << firstPromotedID;
        }
    } else {
        QueueNode* temp = manager.getWaitingFront();
        QueueNode* prev = nullptr;
        bool found = false;
        
        while (temp != nullptr) {
            if (temp->data.ticket_id == ticket_id) {
                if (temp->data.username != currentUser) {
                    console.gotoxy(25, 21);
                    console.showMessage("You can only cancel your own tickets!", 1);
                    console.pressAnyKey();
                    return;
                }
                
                found = true;
                Passenger cancelled = temp->data;
                
                if (prev == nullptr) {
                    QueueNode* toDelete = manager.getWaitingFront();
                    manager = TicketManager();
                } else {
                    prev->next = temp->next;
                    delete temp;
                }
                
                manager.decrementUserTicketCount(cancelled.username);
                manager.pushHistory(4, ticket_id, cancelled, "Cancelled Waiting #");
                
                console.gotoxy(25, 21);
                console.showMessage("Waiting list ticket cancelled!", 0);
                console.gotoxy(27, 22);
                console.setColor(14);
                cout << "User " << cancelled.username << " now has " << manager.getUserTicketCount(cancelled.username) 
                     << "/5 tickets";
                break;
            }
            prev = temp;
            temp = temp->next;
        }
        
        if (!found) {
            console.gotoxy(28, 21);
            console.showMessage("TICKET ID NOT FOUND!", 1);
        }
    }
    
    console.pressAnyKey();
}

void TrainTicketSystem::undoLastTransaction() {
    console.drawTitle();
    console.drawShadowBox(20, 14, 80, 14, 13);
    console.drawMenuHeader("UNDO LAST TRANSACTION", 'U');
    
    if (manager.getHistoryTop() == nullptr) {
        console.gotoxy(35, 20);
        console.showMessage("No action to undo!", 2);
        console.pressAnyKey();
        return;
    }
    
    HistoryNode* top = manager.getHistoryTop();
    int op = top->operation;
    int tid = top->ticketId;
    Passenger saved = top->savedData;
    
    bool success = false;
    
    if(op == 2) {
        success = manager.removeConfirmedTicket(tid);
        if (success) {
            manager.decrementUserTicketCount(saved.username);
            manager.pushHistory(6, "Undone: Booking cancelled");
            console.gotoxy(30, 20);
            console.showMessage("Booking undone successfully!", 0);
            console.gotoxy(28, 21);
            console.setColor(14);
            cout << "User " << saved.username << " now has " << manager.getUserTicketCount(saved.username) 
                 << "/5 tickets";
        }
    }
    else if(op == 3) {
        success = manager.removeWaitingTicket(tid);
        if (success) {
            manager.decrementUserTicketCount(saved.username);
            manager.pushHistory(6, "Undone: Removed from waiting");
            console.gotoxy(28, 20);
            console.showMessage("Wait-list booking undone!", 0);
            console.gotoxy(26, 21);
            console.setColor(14);
            cout << "User " << saved.username << " now has " << manager.getUserTicketCount(saved.username) 
                 << "/5 tickets";
        }
    }
    else if(op == 4) {
        if (manager.canUserBookMoreTickets(saved.username)) {
            manager.addConfirmedTicket(saved);
            manager.incrementUserTicketCount(saved.username);
            manager.pushHistory(6, "Undone: Ticket restored");
            console.gotoxy(28, 20);
            console.showMessage("Cancellation undone successfully!", 0);
            console.gotoxy(26, 21);
            console.setColor(14);
            cout << "User " << saved.username << " now has " << manager.getUserTicketCount(saved.username) 
                 << "/5 tickets";
            success = true;
        } else {
            console.gotoxy(25, 20);
            console.showMessage("Cannot undo: User has reached ticket limit!", 1);
        }
    }
    else if(op == 5) {
        if (manager.removeConfirmedTicket(tid)) {
            manager.decrementUserTicketCount(saved.username);
            if (manager.canUserBookMoreTickets(saved.username)) {
                manager.enqueueWaiting(saved);
                manager.incrementUserTicketCount(saved.username);
                manager.pushHistory(6, "Undone: Moved back to waiting");
                console.gotoxy(28, 20);
                console.showMessage("Promotion undone successfully!", 0);
                console.gotoxy(26, 21);
                console.setColor(14);
                cout << "User " << saved.username << " now has " << manager.getUserTicketCount(saved.username) 
                     << "/5 tickets";
                success = true;
            } else {
                manager.addConfirmedTicket(saved);
                manager.incrementUserTicketCount(saved.username);
                console.gotoxy(25, 20);
                console.showMessage("Could not move back to waiting (limit reached)", 2);
            }
        }
    }
    else {
        console.gotoxy(30, 20);
        console.showMessage("Cannot undo this operation", 2);
        success = false;
    }
    
    if (!success && op != 4 && op != 5) {
        console.gotoxy(30, 20);
        console.showMessage("Could not undo operation!", 1);
    }
    
    manager.popHistory();
    console.pressAnyKey();
}

void TrainTicketSystem::printTicket(const Passenger& p) {
    string trainName, destination, time;
    getTrainDetails(p.train_num, trainName, destination, time);
    
    console.clearScreen();
    console.drawShadowBox(20, 6, 80, 22, 10);
    
    console.setColor(14);
    console.gotoxy(48, 7);
    cout << "TICKET PREVIEW";
    
    console.setColor(11);
    console.gotoxy(23, 9);
    cout << "======================================================================";
    console.gotoxy(23, 10);
    cout << "                    PAKISTAN RAILWAYS TICKET                          ";
    console.gotoxy(23, 11);
    cout << "======================================================================";
    
    console.setColor(7);
    console.gotoxy(23, 12);
    cout << "  Ticket ID:    " << left << setw(50) << p.ticket_id;
    console.gotoxy(23, 13);
    cout << "  Passenger:    " << left << setw(50) << p.name;
    console.gotoxy(23, 14);
    cout << "  Booked By:    " << left << setw(50) << p.username;
    console.gotoxy(23, 15);
    cout << "  ------------------------------------------------------------------";
    console.gotoxy(23, 16);
    cout << "  Train No:     " << left << setw(50) << p.train_num;
    console.gotoxy(23, 17);
    cout << "  Train Name:   " << left << setw(50) << trainName;
    console.gotoxy(23, 18);
    cout << "  Route:        " << left << setw(50) << destination;
    console.gotoxy(23, 19);
    cout << "  Departure:    " << left << setw(50) << time;
    console.gotoxy(23, 20);
    cout << "  ------------------------------------------------------------------";
    console.gotoxy(23, 21);
    cout << "  Seats:        " << left << setw(50) << p.num_of_seats;
    
    string bogieInfo = "Bogie " + to_string(p.bogie_num) + " / Seat " + to_string(p.seat_num);
    console.gotoxy(23, 22);
    cout << "  Allocation:   " << left << setw(50) << bogieInfo;
    
    console.setColor(10);
    console.gotoxy(23, 23);
    cout << "======================================================================";
    
    string totalCharge = "Rs. " + to_string(static_cast<int>(p.charges));
    console.gotoxy(23, 24);
    cout << "  TOTAL FARE:   " << left << setw(50) << totalCharge;
    
    console.gotoxy(23, 25);
    console.setColor(14);
    cout << "  ------------------------------------------------------------------";
    console.gotoxy(23, 26);
    cout << "  User Status:  " << left << setw(50) << (manager.getUserTicketCount(p.username) + 1) << "/5 tickets";
    
    console.setColor(11);
    console.gotoxy(23, 27);
    cout << "======================================================================";
    
    console.setColor(7);
}

void TrainTicketSystem::getTrainDetails(int train_num, string& name, string& dest, string& time) {
    if (train_num == 1001) { name = "Blue Lines Express"; dest = "Karachi -> Lahore"; time = "09:00 AM"; }
    else if (train_num == 1002) { name = "Blue Lines Express"; dest = "Lahore -> Karachi"; time = "12:00 PM"; }
    else if (train_num == 1003) { name = "City Express"; dest = "Lahore -> Islamabad"; time = "08:00 AM"; }
    else if (train_num == 1004) { name = "City Express"; dest = "Islamabad -> Lahore"; time = "11:00 AM"; }
    else if (train_num == 1005) { name = "Peshawar Express"; dest = "Peshawar -> Lahore"; time = "07:00 AM"; }
    else if (train_num == 1006) { name = "Peshawar Express"; dest = "Lahore -> Peshawar"; time = "09:30 AM"; }
    else if (train_num == 1007) { name = "Lala Musa Express"; dest = "Lala Musa -> Sargodha"; time = "01:00 PM"; }
    else if (train_num == 1008) { name = "Lala Musa Express"; dest = "Sargodha -> Lala Musa"; time = "04:00 PM"; }
    else if (train_num == 1009) { name = "Meteor Express"; dest = "Peshawar -> Karachi"; time = "03:35 PM"; }
    else if (train_num == 1010) { name = "Meteor Express"; dest = "Karachi -> Peshawar"; time = "04:15 PM"; }
    else { name = "Unknown"; dest = "Unknown"; time = "Unknown"; }
}

float TrainTicketSystem::calculateCharges(int train_num, int num_of_seats) {
    float base_charge = 0;
    if (train_num == 1001 || train_num == 1002) base_charge = 5000.0;
    else if (train_num == 1003 || train_num == 1004) base_charge = 4500.0;
    else if (train_num == 1005 || train_num == 1006) base_charge = 4000.0;
    else if (train_num == 1007 || train_num == 1008) base_charge = 3500.0;
    else if (train_num == 1009 || train_num == 1010) base_charge = 6000.0;
    
    return base_charge * num_of_seats;
}

void TrainTicketSystem::generateRandomBogieAndSeat(int& bogie_num, int& seat_num) {
    bogie_num = rand() % 15 + 1;
    seat_num = rand() % 50 + 1;
}