#include "TicketManager.h"

TicketManager::TicketManager() : confirmedHead(nullptr), waitingFront(nullptr), 
                               waitingRear(nullptr), historyTop(nullptr), 
                               ticketCounter(1000) {}

bool TicketManager::canUserBookMoreTickets(const string& username) {
    if (userTicketCount.find(username) == userTicketCount.end()) {
        return true;
    }
    return userTicketCount[username] < MAX_TICKETS_PER_USER;
}

int TicketManager::getUserTicketCount(const string& username) {
    if (userTicketCount.find(username) == userTicketCount.end()) {
        return 0;
    }
    return userTicketCount[username];
}

void TicketManager::incrementUserTicketCount(const string& username) {
    userTicketCount[username]++;
}

void TicketManager::decrementUserTicketCount(const string& username) {
    if (userTicketCount.find(username) != userTicketCount.end() && userTicketCount[username] > 0) {
        userTicketCount[username]--;
    }
}

void TicketManager::addConfirmedTicket(const Passenger& p) {
    TicketNode* newNode = new TicketNode;
    newNode->data = p;
    newNode->next = nullptr;
    
    if (confirmedHead == nullptr) {
        confirmedHead = newNode;
    } else {
        TicketNode* temp = confirmedHead;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Passenger TicketManager::removeConfirmedTicketData(int ticket_id) {
    Passenger dummy;
    dummy.ticket_id = 0;
    
    if (confirmedHead == nullptr) return dummy;
    
    TicketNode *current = confirmedHead, *prev = nullptr;
    while (current != nullptr && current->data.ticket_id != ticket_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == nullptr) return dummy;
    
    if (prev == nullptr) {
        confirmedHead = current->next;
    } else {
        prev->next = current->next;
    }
    
    dummy = current->data;
    delete current;
    return dummy;
}

bool TicketManager::removeConfirmedTicket(int ticket_id) {
    Passenger p = removeConfirmedTicketData(ticket_id);
    return (p.ticket_id != 0);
}

int TicketManager::countSeatsForTrain(int train_num) {
    int totalSeats = 0;
    TicketNode* temp = confirmedHead;
    while (temp != nullptr) {
        if (temp->data.train_num == train_num) {
            totalSeats += temp->data.num_of_seats;
        }
        temp = temp->next;
    }
    return totalSeats;
}

TicketNode* TicketManager::findTicketById(int ticket_id) {
    TicketNode* temp = confirmedHead;
    while (temp != nullptr) {
        if (temp->data.ticket_id == ticket_id) return temp;
        temp = temp->next;
    }
    return nullptr;
}

void TicketManager::enqueueWaiting(const Passenger& p) {
    QueueNode* newNode = new QueueNode;
    newNode->data = p;
    newNode->next = nullptr;
    
    if (waitingRear == nullptr) {
        waitingFront = waitingRear = newNode;
    } else {
        waitingRear->next = newNode;
        waitingRear = newNode;
    }
}

Passenger TicketManager::dequeueWaiting() {
    Passenger p;
    p.ticket_id = 0;
    
    if (waitingFront == nullptr) return p;
    
    QueueNode* temp = waitingFront;
    p = temp->data;
    waitingFront = waitingFront->next;
    
    if (waitingFront == nullptr) {
        waitingRear = nullptr;
    }
    
    delete temp;
    return p;
}

bool TicketManager::isWaitingQueueEmpty() {
    return waitingFront == nullptr;
}

bool TicketManager::removeWaitingTicket(int ticket_id) {
    if (waitingFront == nullptr) return false;
    
    QueueNode *current = waitingFront, *prev = nullptr;
    while (current != nullptr && current->data.ticket_id != ticket_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == nullptr) return false;
    
    if (prev == nullptr) {
        waitingFront = waitingFront->next;
        if (waitingFront == nullptr) waitingRear = nullptr;
    } else {
        prev->next = current->next;
        if (current == waitingRear) waitingRear = prev;
    }
    
    delete current;
    return true;
}

void TicketManager::pushHistory(int op, int tid, const Passenger& p, const string& desc) {
    HistoryNode* newNode = new HistoryNode;
    newNode->description = desc + to_string(tid) + " (User: " + p.username + ")";
    newNode->operation = op;
    newNode->ticketId = tid;
    newNode->savedData = p;
    newNode->next = historyTop;
    historyTop = newNode;
}

void TicketManager::pushHistory(int op, const string& desc) {
    HistoryNode* newNode = new HistoryNode;
    newNode->description = desc;
    newNode->operation = op;
    newNode->ticketId = 0;
    Passenger dummy;
    dummy.ticket_id = 0;
    dummy.username = "";
    newNode->savedData = dummy;
    newNode->next = historyTop;
    historyTop = newNode;
}

void TicketManager::popHistory() {
    if (historyTop != nullptr) {
        HistoryNode* temp = historyTop;
        historyTop = historyTop->next;
        delete temp;
    }
}