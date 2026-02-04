#ifndef TRAINTICKETSYSTEM_H
#define TRAINTICKETSYSTEM_H

#include "ConsoleHelper.h"
#include "TicketManager.h"
#include <string>
using namespace std;

class TrainTicketSystem {
private:
    ConsoleHelper console;
    TicketManager manager;
    string currentUser;
    
    bool login();
    void mainMenu();
    void reservation();
    void viewAllTrains();
    void viewConfirmedTickets();
    void viewWaitingList();
    void cancelReservation();
    void viewTransactionHistory();
    void undoLastTransaction();
    void printTicket(const Passenger& p);
    void getTrainDetails(int train_num, string& name, string& dest, string& time);
    float calculateCharges(int train_num, int num_of_seats);
    void generateRandomBogieAndSeat(int& bogie_num, int& seat_num);
    void displayUserTicketStatus();
    
public:
    void run();
};

#endif