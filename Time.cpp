#include"Time.h"
#include<iostream>

using namespace std;

TimeSlot::TimeSlot()
{    
    Hour = 0;
    Minute = 0;

    cout << "Constructor Called for TimeSlot ";
    this->PrintTimeSlot();
}
TimeSlot::TimeSlot(const int& hour,const int& minute)
{
    Hour = hour;
    Minute = minute;

    cout << "Overloaded Constructor Called for TimeSlot ";
    this->PrintTimeSlot();
}

TimeSlot::TimeSlot(const TimeSlot& other)
{    
    Hour = other.Hour;
    Minute = other.Minute;

    cout << "Copy Constructor Called for TimeSlot ";
    this->PrintTimeSlot();
}

void TimeSlot::SetTimeSlot(const int& hour,const int& minute)
{
    Hour = hour;
    Minute = minute;

    cout << "Setter Called for TimeSlot ";
    this->PrintTimeSlot();
}

void TimeSlot::GetTimeSlot(int& hour,int& minute)
{
    hour = Hour;
    minute = Minute;
}

void TimeSlot::PrintTimeSlot() const
{
    cout << Hour << " : " << Minute << endl;
}

int TimeSlot::GetHours() const
{
    return Hour;
}

int TimeSlot::GetMinutes() const
{
    return Minute;
}

bool TimeSlot::operator==(const TimeSlot& other) const
{
    return Hour == other.Hour && Minute == other.Minute; 
}

bool TimeSlot::operator<(const TimeSlot& other) const
{
    if(Hour < other.Hour)
        return 1;
    else if(Hour == other.Hour && Minute < other.Minute)
        return 1;
    
    return 0;
}

bool TimeSlot::operator>(const TimeSlot& other) const
{
    if(Hour > other.Hour)
        return 1;
    else if(Hour == other.Hour && Minute > other.Minute)
        return 1;
    
    return 0;
}

TimeSlot TimeSlot::GetTodayTime()
{
    time_t now = time(0);
    tm* ltm = localtime(&now);

    TimeSlot today(ltm->tm_hour,ltm->tm_min);

    return today;
}

MyString TimeSlot::GetString() const
{
    char buf[8];
    snprintf(buf, 16, "%02d : %02d",Hour,Minute);
    return MyString(buf);
}

ostream& operator<<(ostream& out,const TimeSlot& time)
{
    if(time.Hour >= 0 && time.Hour <= 9)
        out << 0;
    out << time.Hour << ":" ; 
    if(time.Minute >= 0 && time.Minute <= 9)
        out << 0;
    out << time.Minute;
    
    return out;
}
TimeSlot::~TimeSlot()
{
    cout << "Destructor Called for TimeSlot ";
    this->PrintTimeSlot();
}