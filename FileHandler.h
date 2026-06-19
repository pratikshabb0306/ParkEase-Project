#ifndef FILEHANDLER_H;
#define FILEHANDLER_H;

#include "Vehicle.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class FileHandler{
    string filename;
    public:
    FileHandler();
    void saveRecord(Vehicle v,string slotType,float fare);
    void loadAllRecords();
};
#endif