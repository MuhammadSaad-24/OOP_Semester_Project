#ifndef FileNotFound
#define FileNotFound
#include"HospitalException.h"

class Filenotfound : public Hospitalexception
{

public:
    Filenotfound(const char*); 
};

#endif