#include"Date.h"
#include<iostream>

using namespace std;

Day::Day()
{
    Date = Month = 1;
    Year = 1999;

    cout << "Constructor Called for Day " << endl;
    this->PrintDay();
}

Day::Day(const int& date,const int& month,const int& year)
{
    Date = date;
    Month = month;
    Year = year;

    cout << "Overloaded Constructor Called for Day ";
    this->PrintDay();
}

Day::Day(const Day& day)
{
    Date = day.Date;
    Month = day.Month;
    Year = day.Year;
}

void Day::SetDay(const int& date,const int& month,const int& year)
{
    Date = date;
    Month = month;
    Year = year;

    cout << "Setter Called for Day ";
    this->PrintDay();
}

void Day::GetDay(int& date, int& month,int& year)
{
    date = Date;
    month = Month;
    year = Year;
}
int Day::GetDate() const
{
    return Date;
}
int Day::GetMonth() const
{
    return Month;
}
int Day::GetYear() const
{
    return Year;
}

void Day::PrintDay() const
{
    cout << Date << "/" << Month << "/" << Year << endl; 
}

Day Day::GetTodayDate()
{
    time_t now = time(0);
    tm* ltm = localtime(&now);

    Day todaydate(ltm->tm_mday,ltm->tm_mon + 1,ltm->tm_year + 1900);

    return todaydate;
}

Day Day::operator+(const int& days)
{

    Date += days;

    if(Date > 30)
    {
        Date = 1;
        Month++;
    }
    if (Month > 12)
    {
        Month = 1;
        Year++;
    }
    
    return *this;
}

bool Day::operator==(const Day& other) const
{
    return Month == other.Month && Date == other.Date && Year == other.Year;
}

bool Day::operator>(const Day& other) const
{
    if (Year > other.Year)
    {
        return 1;
    }
    else if (Year == other.Year && Month > other.Month)
    {
        return 1;
    }
    else if (Year == other.Year && Month == other.Month && Date > other.Date)
    {
        return 1;
    }

    return 0;
    
}

bool Day::operator<(const Day& other) const
{
    if (Year < other.Year)
    {
        return 1;
    }
    else if (Year == other.Year && Month < other.Month)
    {
        return 1;
    }
    else if (Year == other.Year && Month == other.Month && Date < other.Date)
    {
        return 1;
    }

    return 0;
    
}

MyString Day::GetString()
{
    char buf[16];
    snprintf(buf, 16, "%02d-%02d-%04d", Date, Month, Year);
    return MyString(buf);

}

ostream& operator<<(ostream& out,const Day& date)
{
    if(date.Date >= 0 && date.Date <= 9)
        out << 0;
    out << date.Date << "/";
    
    if(date.Month >= 0 && date.Month <= 9)
        out << 0;
    out << date.Month << "/";
    
    if(date.Month >= 0 && date.Month <= 9)
        out << 0;
    out << date.Year;
    
    return out;
}

Day::~Day()
{
    cout << "Destructor Called for Day ";
    this->PrintDay();
}
