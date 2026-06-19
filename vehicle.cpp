#include "vehicle.h"
Vehicle::Vehicle() {
    licensePlate = "";
    ownerName = "";
    vehicleType = "";
    slotID = "";
    entryTime = 0;
}
Vehicle::Vehicle(string plate, string owner, string type, string slot) {
    licensePlate = plate;
    ownerName = owner;
    vehicleType = type;
    slotID = slot;
    entryTime = time(0);
}