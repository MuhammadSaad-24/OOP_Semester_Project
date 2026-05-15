#include"SecurityLog.h"
#include<iostream>
using namespace std;

//template <typename Type>

SecurityLog::SecurityLog(const int& id,const TimeSlot& time,const Day& date,const int& userID,const MyString& userType,const MyString& status):ID(id),Time(time),date(date)
{
    UserID = userID;
    UserType = userType;
    Status = status;
    
}

ostream& operator<<(ostream& out,const SecurityLog& log)
{
    out << log.ID << ',' << log.Time << ',' << log.date << ',' << log.UserID << ',' << log.UserType << ',' << log.Status << endl;

    return out;
}

int SecurityLog::GetID() const
{
    return UserID;
}

MyString SecurityLog::GetUserType() const
{
    return UserType;
}

Day SecurityLog::GetDate() const
{
    return date;
}

int SecurityLog::GetLogID() const
{
    return ID;
}

TimeSlot SecurityLog::GetTime() const
{
    return Time;
}

MyString SecurityLog::GetStatus() const
{
    return Status;
}