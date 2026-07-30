#include"SecurityLog.h"

SecurityLog::SecurityLog(const int& id,const TimeSlot& time,const Day& date,const int& user,const MyString& userType,const MyString& status):ID(id),BlockTime(time),Blockdate(date),UserID(user)
{
    UserType = userType;
    CurrentStatus = status;   
}

ostream& operator<<(ostream& out,const SecurityLog& log)
{
    out << log.ID << ','  << log.Blockdate << ',' << log.BlockTime << ',' << log.UserType <<',' << log.UserID <<  ',' << log.CurrentStatus << endl;

    return out;
}

bool operator==(const int& Id,const SecurityLog& other)
{
    return Id == other.UserID; 
}

bool SecurityLog::operator==(const int& id)
{
    return id == UserID;
}

int SecurityLog::GetID() const
{
    return ID;
}

MyString SecurityLog::GetUserType() const
{
    return UserType;
}

Day SecurityLog::GetDate() const
{
    return Blockdate;
}

int SecurityLog::GetUserID() const
{
    return UserID;
}

TimeSlot SecurityLog::GetTime() const
{
    return BlockTime;
}

MyString SecurityLog::GetStatus() const
{
    return CurrentStatus;
}

