#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

struct Vehicle {
    string licensePlate;
    string ownerName;
    string vehicleType;
    int slotID;

    Vehicle()
        : licensePlate(""), ownerName(""), vehicleType(""), slotID(-1) {}
};

class Stack {
public:
    Stack();
    void push(Vehicle v);
    Vehicle pop();
    void displayHistory();

private:
    Vehicle history[100];
    int top;
};

Stack::Stack() {
    top = -1;
}

void Stack::push(Vehicle v) {
    if (top < 99)
        history[++top] = v;
    else
        cout << "  History full!\n";
}

Vehicle Stack::pop() {
    if (top >= 0)
        return history[top--];
    return Vehicle();
}

void Stack::displayHistory() {
    if (top == -1) {
        cout << "\n  No history yet.\n";
        return;
    }
    cout << "\n======= Vehicle History =======\n";
    cout << left << setw(12) << "Plate"
         << setw(15) << "Owner"
         << setw(8)  << "Type"
         << setw(8)  << "Slot" << "\n";
    cout << string(45, '-') << "\n";
    for (int i = top; i >= 0; i--) {
        cout << left << setw(12) << history[i].licensePlate
             << setw(15) << history[i].ownerName
             << setw(8)  << history[i].vehicleType
             << setw(8)  << history[i].slotID << "\n";
    }
}
