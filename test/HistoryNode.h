#ifndef HISTORYNODE_H
#define HISTORYNODE_H

#include "Passenger.h"
#include <string>
using namespace std;

class HistoryNode {
public:
    string description;
    int operation;
    int ticketId;
    Passenger savedData;
    HistoryNode* next;
    HistoryNode();
};

#endif