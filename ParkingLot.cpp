#include "ParkingLot.h"
#include <iostream>
#include <string>

using namespace std;

ParkingLot::ParkingLot(){
    totalSlots=ROWS*COLS;
    availableSlots=totalSlots;
int count=1;
for(int i=0;i<ROWS;i++){
    for(int j=0;j<COLS;j++){
        if(i==2 && j<2){
            grid[i][j].type = "VIP";
            grid[i][j].slotID = string("V0") + to_string(j+1);
        }
        else{
            grid[i][j].type = "Regular";
            string num = (count < 10)
                ? string("S0") + to_string(count)
                : string("S") + to_string(count);
            grid[i][j].slotID = num;
            count++;
        }
    }
}
}
void ParkingLot::displayGrid(){
    cout<<"\n========= PARKING LOT GRID =========\n";
    cout<<"[ -- ]=Free   [xxxx]=Occupied\n";
    cout<<"VIP slots: V01, V02(last row)\n\n";
    for(int i=0;i<ROWS;i++){
        cout<<" ";
        for(int j=0;j<COLS;j++){
            grid[i][j].display();
            cout<<" ";
        }
        cout<<"\n";
    }
    cout<<"\n Total: "<<totalSlots
        <<" | Available:"<<availableSlots<<
        "|Occupied:"<<totalSlots-availableSlots<<"\n";
}
string ParkingLot::findSlot(string preference){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].type == preference && !grid[i][j].isOccupied()){
                return grid[i][j].slotID;
            }
        }
    }
    return "";
}
string ParkingLot::getSlotType(string slotID){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].slotID==slotID){
                return grid[i][j].type;
            }
        }
    }
    return "Unknown";
}
bool ParkingLot::parkVehicle(Vehicle& v,string preference){
    string slot=findSlot(preference);
    if(slot==""){
        string other=(preference=="Regular")?"VIP":"Regular";
        slot=findSlot(other);        
    }
    if(slot==""){
        cout << "\n  Sorry! Parking lot is FULL.\n";
        return false;
    }
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].slotID==slot){
                grid[i][j].isOccupied=true;
                grid[i][j].vehiclePlate=v.licensePlate;
                v.slotID=slot;
                availableSlots--;
                cout<<"\n Vehicle parked at slot: "<<slot<<
                "("<<grid[i][j].type<<" )\n";
                return true;
            }
        }
    }
    return false;
}
Vehicle ParkingLot::removeVehicle(string plate){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].vehiclePlate==plate && grid[i][j].isOccupied){
                Vehicle v;
                v.licensePlate=plate;
                v.slotID=grid[i][j].slotID;
                grid[i][j].isOccupied=false;
                grid[i][j].vehiclePlate="";
                availableSlots++;
                cout<<"\n Vehicle with plate "<<plate<<" removed from slot "<<v.slotID<<"\n";
                return v;
            }
        }}
    return Vehicle();
}
bool ParkingLot::isVehicleParked(string plate){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(grid[i][j].vehiclePlate==plate)
                return true;
        }}
    return false;
}

