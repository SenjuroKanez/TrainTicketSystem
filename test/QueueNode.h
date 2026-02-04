#ifndef QUEUENODE_H
#define QUEUENODE_H

#include "Passenger.h"

class QueueNode {
public:
    Passenger data;
    QueueNode* next;
    QueueNode();
};

#endif