#include<iostream>
#include<Address.h>
using namespace std;

Address::Address(const int& HN,const char& B,const int& SN,const string& C)//constructor for address
{
    HouseNo = HN;
    Block = B;
    StreetNo = SN;
    City = C;
}

void Address::Display() const// prints: Address: HN-B streetNo.SN, city };
{
    cout << "Address : " << HouseNo << '-' << Block << StreetNo << ',' << City << endl;  
}
