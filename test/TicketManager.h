#ifndef TICKETMANAGER_H
#define TICKETMANAGER_H

#include "Passenger.h"
#include "TicketNode.h"
#include "QueueNode.h"
#include "HistoryNode.h"
#include <string>
#include <map>
using namespace std;

class TicketManager {
private:
    TicketNode* confirmedHead;
    QueueNode* waitingFront;
    QueueNode* waitingRear;
    HistoryNode* historyTop;
    int ticketCounter;
    static const int MAX_CAPACITY = 50;
    static const int MAX_TICKETS_PER_USER = 5;
    map<string, int> userTicketCount;
    
public:
    TicketManager();
    
    bool canUserBookMoreTickets(const string& username);
    int getUserTicketCount(const string& username);
    void incrementUserTicketCount(const string& username);
    void decrementUserTicketCount(const string& username);
    
    void addConfirmedTicket(const Passenger& p);
    bool removeConfirmedTicket(int ticket_id);
    Passenger removeConfirmedTicketData(int ticket_id);
    int countSeatsForTrain(int train_num);
    TicketNode* findTicketById(int ticket_id);
    
    void enqueueWaiting(const Passenger& p);
    Passenger dequeueWaiting();
    bool isWaitingQueueEmpty();
    bool removeWaitingTicket(int ticket_id);
    
    void pushHistory(int op, int tid, const Passenger& p, const string& desc);
    void pushHistory(int op, const string& desc);
    void popHistory();
    
    int getTicketCounter() { return ticketCounter; }
    void incrementTicketCounter() { ticketCounter++; }
    
    TicketNode* getConfirmedHead() { return confirmedHead; }
    QueueNode* getWaitingFront() { return waitingFront; }
    HistoryNode* getHistoryTop() { return historyTop; }
};

#endif