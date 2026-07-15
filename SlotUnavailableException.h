#ifndef SLOTUNAVALIBLE_H
#define SLOTUNAVALIBLE_H

#include"HospitalException.h"
#include"Time.h"
#include"Date.h"
#include<cstring>

class SlotUnavailable : public Hospitalexception
{

public:
    SlotUnavailable(const TimeSlot,const Day);
    const MyString what() const;
};

#endif