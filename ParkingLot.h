#ifndef PARKINGLOT_H
#define PARKINGLOT_H

#include <string>
#include "ParkingSlot.h"

// Forward declarations to avoid recursive includes in header
class Vehicle;

class ParkingLot{
    static const int ROWS = 3;
    static const int COLS=4;
    ParkingSlot grid[ROWS][COLS];
    int totalSlots;
    int availableSlots;
    std::string findSlot(const std::string& preference);
    public:
    ParkingLot();
    void displayGrid();
    std::string parkVehicle(Vehicle& v, const std::string& preference);
    Vehicle removeVehicle(const std::string& plate);

};
#endif