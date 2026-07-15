#include"InsufficientFundsException.h"
#include<iostream>

using namespace std;

Insufficientfunds::Insufficientfunds(const float& balance,const float& required):Hospitalexception("")
{
    char temp[100] = "Not Enough Balance ! Required : %2f PKR Balance : %2f PKR";
    char message[130];
    
    snprintf(message,200,temp,required,balance);
    Message = message;
}

const MyString Insufficientfunds::what() const
{
    return Message;
}

