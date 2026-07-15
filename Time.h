#ifndef TIME
#define TIME
#include<ctime>
#include"MyString.h"

class TimeSlot
{
protected:
    int Hour;
    int Minute;
public:
    TimeSlot();
    TimeSlot(const int&,const int&);
    TimeSlot(const TimeSlot&);
    void SetTimeSlot(const int&,const int&);
    void GetTimeSlot(int&,int&);
    void PrintTimeSlot() const;
    int GetMinutes() const;
    int GetHours() const;
    bool operator==(const TimeSlot&) const;
    bool operator<(const TimeSlot&) const;
    bool operator>(const TimeSlot&) const;
    MyString GetString() const;
    static TimeSlot GetTodayTime();
    friend ostream& operator<<(ostream& out,const TimeSlot& time);
    ~TimeSlot();
};

#endif