#include"InsufficientFundsException.h"
#include<iostream>

using namespace std;

Insufficientfunds::Insufficientfunds(const float& balance,const float& required):Hospitalexception("")
{
    char temp[100] = "Not Enough Balance ! Required : %2f PKR Balance : %2f PKR";
    
    snprintf(Message,200,temp,required,balance);
    int size = MyString::MyStrlen(Message);
    Message[size] = '\0';
}