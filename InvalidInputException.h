#ifndef INVALIDINPUT_H
#define INVALIDINPUT_H

#include"HospitalException.h"

class Invalidinput : public Hospitalexception
{
public:
    Invalidinput(const MyString);
    const MyString what() const;    
};

#endif