#ifndef DATE
#define DATE
#include<ctime>
#include"MyString.h"

class Day
{
protected:
    int Date;
    int Month;
    int Year;
public:
    Day();
    Day(const int&,const int&,const int&);
    Day(const Day&);
    void SetDay(const int&,const int&,const int&);
    void GetDay(int&,int&,int&);
    int GetDate() const;
    int GetMonth() const;
    int GetYear() const;
    void PrintDay() const;
    static Day GetTodayDate();
    Day operator+(const int& days);
    bool operator==(const Day&) const;
    bool operator>(const Day&) const;
    bool operator<(const Day&) const;
    MyString GetString();
    friend ostream& operator<<(ostream& out,const Day& date);
    ~Day();
};

#endif