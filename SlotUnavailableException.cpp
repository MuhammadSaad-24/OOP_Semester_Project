#include<iostream>
#include "SlotUnavailableException.h"
#include"HospitalException.h"
using namespace std;

SlotUnavailable::SlotUnavailable(const TimeSlot time,const Day day):Hospitalexception("")
{
    snprintf(Message,200,"Slot Unavalible foe Date : %02d/%02d/%04d Time : %02d:%02d",day.GetDate(),day.GetMonth(),day.GetYear(),time.GetHours(),time.GetMinutes());
    int size = MyString::MyStrlen(Message);
    Message[size] = '\0';
} 