#include<iostream>
#include "SlotUnavailableException.h"
#include"HospitalException.h"
using namespace std;

SlotUnavailable::SlotUnavailable(const TimeSlot time,const Day day):Hospitalexception("")
{
    char message[100];
    snprintf(message,200,"Slot Unavalible for Date : %02d/%02d/%04d Time : %02d:%02d",day.GetDate(),day.GetMonth(),day.GetYear(),time.GetHours(),time.GetMinutes());
    
    Message = message;
}

const MyString SlotUnavailable::what() const
{
    return Message;
} 