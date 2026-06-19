// ParkingSlot implementation placeholder.
// The original include could not resolve ParkingSlot.h from this translation unit.
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;
class ParkingSlot {
    public:
        int slotID;
        bool isOccupied;
        std::string vehicle_type;
        std::string vehiclePlate;
        ParkingSlot();
        void display();
};

ParkingSlot::ParkingSlot() {
    slotID       = -1;
    isOccupied   = false;
    vehiclePlate = "";
}

void ParkingSlot::display() {
    if (isOccupied)
        cout << "[" << setw(4) << vehiclePlate.substr(0, 4) << "]";
    else
        cout << "[ " << slotID << " ]";
}
