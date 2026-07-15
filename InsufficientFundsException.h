#ifndef INSUFFICIENTFUNDS_H
#define INSUFFICIENTFUNDS_H

#include"HospitalException.h"
#include"MyString.h"

class Insufficientfunds:public Hospitalexception
{
public:
    Insufficientfunds(const float&,const float&);
    const MyString what() const; 
};

#endif