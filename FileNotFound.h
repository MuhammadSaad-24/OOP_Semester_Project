#ifndef FILENOTFOUND_H
#define FILENOTFOUND_H

#include"HospitalException.h"

class Filenotfound : public Hospitalexception
{

public:
    Filenotfound(const MyString); 
    const MyString what() const;
};

#endif