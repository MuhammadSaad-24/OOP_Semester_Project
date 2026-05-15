#ifndef ADDRESS
#define ADDRESS

#include<iostream>
using namespace std;

class Address
{
private:
    int HouseNo;
    int StreetNo;
    char Block;
    string City;    
public:
    Address(const int&,const char&,const int&,const string&); 
    
    void Display() const;
};

#endif