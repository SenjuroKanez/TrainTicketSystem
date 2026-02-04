#ifndef TICKETNODE_H
#define TICKETNODE_H

#include "Passenger.h"

class TicketNode {
public:
    Passenger data;
    TicketNode* next;
    TicketNode();
};

#endif