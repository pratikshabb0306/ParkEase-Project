#include "FileHandler.h"

FileHandler::FileHandler() {
    filename = "records.txt";
}

void FileHandler::saveRecord(Vehicle v, string slotType, float fare) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << v.licensePlate << ","
             << v.ownerName    << ","
             << v.vehicleType  << ","
             << v.slotID       << ","
             << slotType       << ","
             << fare           << "\n";
        file.close();
    }
}

void FileHandler::loadAllRecords() {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "\n  No saved records found.\n";
        return;
    }
    string line;
    cout << "\n======= Saved Records =======\n";
    cout << left << setw(12) << "Plate"
         << setw(15) << "Owner"
         << setw(8)  << "Type"
         << setw(8)  << "Slot"
         << setw(10) << "SlotType"
         << "Fare\n";
    cout << string(60, '-') << "\n";
    while (getline(file, line)) {
        string fields[6];
        int idx    = 0;
        string token = "";
        for (char c : line) {
            if (c == ',') { fields[idx++] = token; token = ""; }
            else token += c;
        }
        fields[idx] = token;
        cout << left << setw(12) << fields[0]
             << setw(15) << fields[1]
             << setw(8)  << fields[2]
             << setw(8)  << fields[3]
             << setw(10) << fields[4]
             << "Rs. "   << fields[5] << "\n";
    }
    file.close();
}
