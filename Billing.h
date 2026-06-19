#ifndef BILLING_H
#define BILLING_H

#include "Vehicle.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

class Billing {
public:
    float rateRegular;
    float rateVIP;

    Billing();
    float calculateFare(time_t entry, time_t exitTime, string slotType);
    void generateReceipt(Vehicle v, string slotType, float fare);
};

#endif