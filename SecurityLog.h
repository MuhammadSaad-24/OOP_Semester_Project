#ifndef SECURITYLOG_H
#define SECURITYLOG_H

#include"Template.h"
#include"MyString.h"
#include"Filehandler.h"
#include"Time.h"
#include"Date.h"

class SecurityLog
{
private:
    const int ID;
    //Type* User;
    int UserID;
    MyString UserType;
    TimeSlot Time;
    Day date;
    MyString Status;
public:
    SecurityLog(const int& id,const TimeSlot&,const Day&,const int& userID,const MyString& userType,const MyString& status);
    friend ostream& operator<<(ostream& out,const SecurityLog& log);   
    int GetID() const;
    int GetLogID() const;
    TimeSlot GetTime() const;
    MyString GetUserType() const;
    Day GetDate() const;
    MyString GetStatus() const;
};
#endif