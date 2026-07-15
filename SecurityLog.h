#ifndef SECURITYLOG_H
#define SECURITYLOG_H

#include"Template.h"
#include"MyString.h"
#include"Time.h"
#include"Date.h"

#include<iostream>
using namespace std;

class SecurityLog
{
private:
    const int ID;
    const int UserID;
    MyString UserType;
    TimeSlot BlockTime;
    Day Blockdate;
    MyString CurrentStatus;
public:
    SecurityLog(const int& id,const TimeSlot&,const Day&,const int&,const MyString& userType,const MyString& status);
    friend ostream& operator<<(ostream& out,const SecurityLog& log);   
    int GetID() const;
    int GetLogID() const;
    TimeSlot GetTime() const;
    MyString GetUserType() const;
    Day GetDate() const;
    MyString GetStatus() const;
};


#endif