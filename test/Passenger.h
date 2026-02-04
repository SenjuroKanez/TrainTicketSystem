#ifndef PASSENGER_H
#define PASSENGER_H

#include <string>
using namespace std;

class Passenger {
public:
    string name;
    int train_num;
    int num_of_seats;
    int bogie_num;
    int seat_num;
    float charges;
    int ticket_id;
    string username;
};

#endif