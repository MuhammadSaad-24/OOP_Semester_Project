#include"HospitalException.h"
#include<iostream>

using namespace std;

Hospitalexception::Hospitalexception(const char* message)
{
    int count = 0;  
    while ( message[count] != '\0')
    {
        Message[count] = message[count];
        count++;
    }
    Message[count] = '\0';
}
const char* Hospitalexception::what() const
{
    return Message;
}