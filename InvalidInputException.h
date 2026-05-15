#ifndef INVALIDINPUT_H
#define INVALIDINPUT_H

#include"HospitalException.h"

class Invalidinput : public Hospitalexception
{
public:
    Invalidinput(const char*);    
};

#endif