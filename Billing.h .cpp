#include "Billing.h"
Billing::Billing(){
    rateRegular=50.0;
    rateVIP=100.0;
}
float Billing::calculateFare(time_t entry,time_t exitTime,string slotType){
    double seconds=difftime(exitTime,entry);
    float hours=max(1.0f,(float)(seconds/3600.0));
    float rate=(slotType=="VIP")?rateVIP:rateRegular;
    return hours*rate;
}
void Billing::generateReceipt(Vehicle v, string slotType, float fare){
time_t now=time(0);
cout<<"\n╔══════════════════════════════╗\n";
cout<<"║      PARKING RECEIPT     ║\n";
cout<<"╟──────────────────────────────╢\n";
cout<<"║ Owner: "<<left<<setw(19)<<v.ownerName<<"||\n";
cout<<"║ Plate:"<<left<<setw(19)<<v.licensePlate<<"||\n";
cout<<"║ Slot:"<<left<<setw(19)<<v.slotID<<"||\n";
cout<<"║ Type:"<<left<<setw(19)<<slotType<<"||\n";
cout << "╠══════════════════════════════╣\n";
double seconds=difftime(now,v.entryTime);
int hrs=max(1,(int)(seconds/3600));
cout<<"║ Duration: "<<left<<setw(18)<<(to_string(hrs)+" hour(s)")<<"||\n";
cout<<"║ Fare :Rs. "<<left<<setw(15)<<fare<<"||\n";
cout << "╚══════════════════════════════╝\n";
}