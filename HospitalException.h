#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H


#include"MyString.h"

class Hospitalexception
{
protected:
    MyString Message;
public:
    Hospitalexception();
    Hospitalexception(const MyString);
    virtual const MyString what() const;
};

#endif