#include"bill.h"
#include<iostream>
using namespace std;

Bill::Bill(const int& id,Patient*& pat, Appointment* app,const float& amount,const Day& date,const MyString& Status) : BillID(id)
{
    patient = pat;
    appointment = app;
    Date = date;
    Amount = amount;
    PaymentStatus = Status;
}
int Bill::GetID() const
{
    return BillID;
}

Day Bill::GetDate()
{
    return Date;
}

float Bill::GetAmount() const
{
    return Amount;
}

void Bill::SetPaymentStatus(const MyString& NewStatus)
{
    PaymentStatus = NewStatus;
}
MyString Bill::GetPaymentStatus() const
{
    return PaymentStatus;
}

bool Bill::ComparePID(Patient* obj)
{
    if(obj->GetID() == patient->GetID())
    {
        return true;
    }
    
    return false;
}

Patient* Bill::GetPatient()
{
    return patient;
}

Appointment* Bill::GetAppointment()
{
    return appointment;
}

ostream& operator<<(ostream& out,const Bill& bill)
{
    out << bill.BillID << ',' << bill.patient->GetID() << ',' << bill.appointment->GetID() << ',' << bill.Amount << ',' << bill.PaymentStatus << ',' << bill.Date << endl;
    return out;
}

bool operator==(const int& other,const Bill& o)
{
    return o.BillID == other;
}
bool Bill::operator==(const int& other) const
{
    return BillID == other;
}
Bill::~Bill()
{
    patient = nullptr;
    appointment = nullptr;
}