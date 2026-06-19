#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <ctime>
using namespace std;

class Vehicle {
public:
    string licensePlate;
    string ownerName;
    string vehicleType;   // Car, Bike, Truck
    string slotID;
    time_t entryTime;

    Vehicle();
    Vehicle(string plate, string owner, string type, string slot);
};

#endif
