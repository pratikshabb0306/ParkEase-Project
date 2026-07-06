#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <chrono>

using namespace std;
using Clock = chrono::system_clock;
string toUpperString(const string &text);
bool equalsIgnoreCase(const string &a, const string &b);
string normalizePreference(string preference);

class ParkingSlot{
public:
    string slotID;
    string type;        // "Regular" or "VIP"
    bool isOccupied;
    string vehiclePlate;

    ParkingSlot() {
        slotID = "";
        type = "Regular";
        isOccupied = false;
        vehiclePlate = "";
    }

    void display() {
        if (isOccupied)
            cout << "[" << setw(4) << vehiclePlate.substr(0, 4) << "]";
        else
            cout << "[ " << slotID << " ]";
    }
};
class Vehicle {
public:
    string licensePlate;
    string ownerName;
    string vehicleType;   // Car, Bike, Truck
    string slotID;
    Clock::time_point entryTime;
    bool hasEntryTime;

    Vehicle() {
        licensePlate = "";
        ownerName = "";
        vehicleType = "";
        slotID = "";
        hasEntryTime = false;
    }

    Vehicle(string plate, string owner, string type, string slot) {
        licensePlate = plate;
        ownerName = owner;
        vehicleType = type;
        slotID = slot;
        entryTime = Clock::now();
        hasEntryTime = true;
    }
};
class Stack {
    Vehicle history[100];
    int top;

public:
    Stack() { top = -1;}

    void push(Vehicle v) {
        if (top < 99)
            history[++top] = v;
        else
            cout << "History full!\n";
    }

    Vehicle pop() {
        if (top >= 0)
            return history[top--];
        return Vehicle();
    }

    void displayHistory() {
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
};
class Billing {
    public:
    float rateRegular=20.0; //Rs.20/hr
    float rateVIP=50.0 ;    //Rs.50/hr
    float calculateFare(Clock::time_point entry,Clock::time_point exitTime,string slotType){
        long seconds = chrono::duration_cast<chrono::seconds>(exitTime - entry).count();
        int hours = max(1L, (seconds + 3599) / 3600); // round up to full hours
        string normalizedType = slotType;
        for (char &c : normalizedType) c = toupper(c);
        float rate = (normalizedType == "VIP") ? rateVIP : rateRegular;
        return hours * rate;
    }
    void generateReceipt(Vehicle v,Clock::time_point exitTime,string slotType,float fare){
       cout<<"\n||======================||\n";
         cout<<"||    PARKING RECEIPT   ||\n";
            cout<<"||======================||\n";
            cout<<"||Owner :"<<left<<setw(19)<<v.ownerName<<"||\n";
            cout<<"||Plate :"<<left<<setw(19)<<v.licensePlate<<"||\n";
            cout<<"||Vehicle: "<<left<<setw(19)<<v.vehicleType<<"||\n";
            cout<<"||Slot :"<<left<<setw(19)<<v.slotID<<"||\n";
            cout<<"||Type :"<<left<<setw(19)<<slotType<<"||\n";
            cout<<"||=======================||\n";

            long seconds = chrono::duration_cast<chrono::seconds>(exitTime - v.entryTime).count();
            int hrs = max(1L, (seconds + 3599) / 3600);
            cout<<"||Duration: "<<left<<setw(18)<<(to_string(hrs)+" hour(s)")<<"||\n";
        cout<<fixed<<setprecision(2);
        cout<<"||Fare :Rs."<<left<<setw(15)<< fare <<"||\n";
        cout.unsetf(ios::fixed);
        cout<<"||=======================||\n";
      }
};

class FileHandler {
 string filename="records.txt";
 public:
 void saveRecord(Vehicle v,string slotType,float fare){
    ofstream file(filename,ios::app);
    if(file.is_open()){
        file<<v.licensePlate<<","<<v.ownerName<<","<<v.vehicleType<<","
        <<v.slotID<<","<<slotType<<","<<fixed<<setprecision(2)<<fare<<"\n";
        file.close();
    }
 }
 void loadAllRecords(){
    ifstream file(filename);
    if(!file.is_open()){
        cout<<"\nNo records found.\n";
        return;
    }
    string line;
    cout<<"\n======= Saved Records =======\n";
    cout << left << setw(12) << "Plate"
             << setw(15) << "Owner"
             << setw(8)  << "Type"
             << setw(8)  << "Slot"
             << setw(10) << "SlotType"
             << "Fare\n";
        cout << string(60, '-') << "\n";
        while (getline(file, line)) {
            // parse CSV line
            string fields[6];
            int idx = 0;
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
                 << "Rs. " << fields[5] << "\n";
        }
    file.close();
 }
};
 ///-------------------------
 //Parkinglot class
 class ParkingLot{
    static const int ROWS=3;
    static const int COLS=4;
    ParkingSlot grid[ROWS][COLS];
    int totalSlots;
    int availableSlots;
   public:
   ParkingLot(){
    totalSlots=ROWS*COLS;
    availableSlots=totalSlots;
    // Initialize slot IDs:
    int count=1;
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(i==2 &&j<2){
                grid[i][j].type="VIP";
                grid[i][j].slotID="V0"+to_string(j+1);
            }else{
                grid[i][j].type="Regular";
                string num=(count<10)?"S0"+to_string(count):"S"+to_string(count);
                grid[i][j].slotID=num;
                count++;
            }
        }
    }
   }
   void displayGrid(){
    cout<<"\n===PARKING LOT=========\n";
    cout<<"[ -- ]=FREE [ XXXX ] = Occupied\n";
    cout<< " VIP SLOTS ARE IN THE LAST ROW(V01,V02)\n\n";
    for(int i=0;i<ROWS;i++){
        cout<<" ";
        for(int j=0;j<COLS;j++){
            grid[i][j].display();
            cout<<" ";
        }
        cout<<"\n";
   }
   cout<<"\n Total:"<<totalSlots<<" | Available:"<<availableSlots
   <<"| Occupied:"<<totalSlots-availableSlots<<"\n";
   }
 //return slotId of found slot,or "" if full
 string findSlot(string preference){
    preference = toUpperString(preference);
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(!grid[i][j].isOccupied && toUpperString(grid[i][j].type)==preference){
                return grid[i][j].slotID;
            }
        }
    }
    return "";
}
string getSlotType(string slotID){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].slotID==slotID){
                return grid[i][j].type;
            }
        }
    }
    return "Regular";
}
bool parkingVehicle(Vehicle &v, string preference){
    string slot=findSlot(preference);
    if(slot==""){
        cout<<"\n Sorry! Parking lot is FULL.\n";
        return false;
    }
    //assign slot
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].slotID==slot){
                grid[i][j].isOccupied=true;
                grid[i][j].vehiclePlate=v.licensePlate;
                v.slotID=slot;
                availableSlots--;
                cout<<"\n Vehicle parked at slot: "<<slot<<
                "("<<grid[i][j].type<< ")\n";
                return true;
            }
        }
    }
    return false;
}
//returns the vehicle that was removed ,or empty if vehicle is not found
Vehicle removeVehicle(string plate){
   for(int i=0;i<ROWS;i++){
    for(int j=0;j<COLS;j++){
        if(grid[i][j].vehiclePlate==plate && grid[i][j].isOccupied)
        {
          grid[i][j].isOccupied=false;
          grid[i][j].vehiclePlate="";
          availableSlots++;
          Vehicle v;
          v.licensePlate=plate;
          v.slotID=grid[i][j].slotID;
          return v;
        }
    }
   }
   return Vehicle();  //not found
}
//Find a parked vehicle's entry time(we store vehicles separately in main,so we can easily access their details)
bool isVehicleParked(string plate){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].vehiclePlate==plate && grid[i][j].isOccupied)
                return true;
        }
    }
    return false;
}
};
// ===============================================
// ACTIVE VEHICLES TRACKER (simple array in main)
//================================================
Vehicle activeVehicles[100];
int activeCount = 0;
void addActive(Vehicle v){
    if(activeCount < 100)
        activeVehicles[activeCount++] = v;
}
Vehicle getAndRemoveActive(string plate){
    for(int i=0;i<activeCount;i++){
        if(activeVehicles[i].licensePlate==plate){
            Vehicle v = activeVehicles[i];
            // shift left
            for(int j=i;j<activeCount-1;j++){
                activeVehicles[j]=activeVehicles[j+1];
            }
            activeCount--;
            return v;
        }
    }
    return Vehicle();
}

string toUpperString(const string &text) {
    string result = text;
    for (char &c : result)
        c = toupper(c);
    return result;
}

bool equalsIgnoreCase(const string &a, const string &b) {
    return toUpperString(a) == toUpperString(b);
}

string normalizePreference(string preference) {
    string normalized = toUpperString(preference);
    if (normalized == "VIP" || normalized == "V")
        return "VIP";
    if (normalized == "REGULAR" || normalized == "R")
        return "Regular";
    return "Regular";
}

//=============================
// HELPER-Clear screen
//=============================
void clearScreen(){
    cout<<"\n";  //simple separator instead of system("cls")
}

//==================================
//MAIN
//==================================
int main(){
    ParkingLot lot;
    Billing billing;
    FileHandler fh;
    Stack history;
    int choice;
    cout<<"================================\n";
    cout<<"|| WELCOME to ParkEase    ||\n";
    cout<<"|| Smart Parking System v1.0 || \n";
    cout<<"=================================\n";
    do{
      cout<<"\n========MAIN MENU========\n";
      cout<<"1.View Parking Grid\n";
      cout<<"2.Park a Vehicle\n";
      cout<<"3.Exit a Vehicle(+Get bill)\n";
      cout<<"4.view Transaction History\n";
      cout<<"5.View Saved Records(File)\n";
      cout<<"6.Exit ParkEase\n";
      cout<<"=============================\n";
      cout<<"Enter your choice: ";
      cin>>choice;
      switch (choice){
        //--1.view grid------
  case 1:{
    lot.displayGrid();
    break;
  }
    //--2.Park a vehicle------
    case 2:{
        string plate, owner, type, pref;
        cout<<"\n----PARK A VEHICLE---\n";
        cout<<"Enter License Plate: "; cin>>plate;
        if(lot.isVehicleParked(plate)){
            cout<<"\n Vehicle "<<plate<<" is already parked!\n";
            break;
        }
        cin.ignore();
        cout<<"Enter Owner Name: "; getline(cin, owner);
        cout<<"Enter Vehicle Type(Car,Bike,Truck): "; cin>>type;
        cout<<"Enter Preferred Slot (Regular/VIP): "; cin>>pref;
        string normalizedPref = normalizePreference(pref);
        if (!equalsIgnoreCase(pref, "Regular") && !equalsIgnoreCase(pref, "VIP") && !equalsIgnoreCase(pref, "R") && !equalsIgnoreCase(pref, "V")) {
            cout<<"\n Invalid preference entered. Defaulting to Regular slot.\n";
        }
        Vehicle v(plate, owner, type, "");
        if (lot.parkingVehicle(v, normalizedPref)) {
            addActive(v);
            time_t tt = Clock::to_time_t(v.entryTime);
            cout<<" Entry Time: "<<ctime(&tt);
        } else {
            string alternate = (normalizedPref == "VIP") ? "Regular" : "VIP";
            string altSlot = lot.findSlot(alternate);
            if (!altSlot.empty()) {
                cout<<"\n No "<<normalizedPref<<" slot available. "<<alternate<<" slot is available. Park there instead? (y/n): ";
                char answer; cin>>answer;
                if (answer=='y' || answer=='Y') {
                    if (lot.parkingVehicle(v, alternate)) {
                        addActive(v);
                        time_t tt = Clock::to_time_t(v.entryTime);
                        cout<<" Entry Time: "<<ctime(&tt);
                    }
                } else {
                    cout<<"\n Parking cancelled.\n";
                }
            } else {
                cout<<"\n Sorry! No parking slots are available at this time.\n";
            }
        }
        break;
       }
    //--3.Exit a vehicle------
    case 3:{
        string plate;
        cout<<"\n----EXIT A VEHICLE---\n";
        cout<<"Enter License Plate: "; cin>>plate;
        if(!lot.isVehicleParked(plate)){
            cout<<"\n Vehicle not found in parking lot!\n";
            break;
        }
        Vehicle v = getAndRemoveActive(plate);
        if (v.licensePlate.empty()) {
            cout<<"\n Error: vehicle record not found in active vehicles.\n";
            break;
        }
        Vehicle removed = lot.removeVehicle(plate);
        v.slotID = removed.slotID;
        string slotType = lot.getSlotType(v.slotID);
        Clock::time_point exitTime = Clock::now();
        float fare = billing.calculateFare(v.entryTime, exitTime, slotType);
        billing.generateReceipt(v, exitTime, slotType, fare);
        history.push(v);
        fh.saveRecord(v, slotType, fare);
        cout<<"\n Vehicle exited. Record saved.\n";
        break;
    }
    //------4. View History-------------------
    case 4:{
        history.displayHistory();
        break;
    }
    //------5.View File Records-------------------
    case 5:{
        fh.loadAllRecords();
        break;
    }
    case 6:{
        cout<<"\n Thank you for using ParkEase! Goodbye\n";
        break;
    }
    default:{
        cout << "\n  Invalid choice. Try again.\n"; 
    }
}
    } while(choice!=6);
    return 0;
}
