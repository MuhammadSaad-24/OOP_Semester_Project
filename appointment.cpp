#include"appointment.h"
#include<iostream>

using namespace std;

Appointment::Appointment(const int& id,const Day& d,const TimeSlot& t, Doctor*& doc, Patient*& pat,const MyString& astatus) : ID(id), date(d),time(t) 
{
    doctor = doc;
    patient = pat;
    
    if(date < Day::GetTodayDate() && Validator::ValidateToLowerString("pending",astatus))
    {
        AppointmentStatus = "No-Show";
    }
    else
        AppointmentStatus = astatus;
}

MyString Appointment::GetAppointmentStatus() const
{
    return AppointmentStatus;
}

void Appointment::SetAppointmentStatus(const MyString& Newstatus)
{
    AppointmentStatus = Newstatus;
}

Day Appointment::GetDate()
{
    return date;
}
TimeSlot Appointment::GetTime()
{
    return time;
}
void Appointment::DisplayAppointment() const
{
    cout << "Appointment ID : " << ID << endl;
    cout << "Doctor Name : " << doctor->GetName() << endl;
    date.PrintDay();
    time.PrintTimeSlot();
}

ostream& operator<<(ostream& out,const Appointment& appointment)
{
    out << appointment.ID <<  ',' << appointment.patient->GetID() << ',' << appointment.doctor->GetID() << ',' << appointment.date << ',' << appointment.time << ',' << appointment.AppointmentStatus << endl;
    
    return out;
} 

void Appointment::CancelAppointment()
{
    AppointmentStatus = "Cancelled";
}

bool Appointment::CompareDID(Doctor* obj)
{
    if(obj->GetID() == doctor->GetID())
    {
        return true;
    }

    return false;
}

bool Appointment::operator==(const Appointment& other) const
{
    return ID == other.ID;
}

bool operator==(const int& ID,const Appointment& other)
{
    return ID == other.ID;
}

bool Appointment::operator==(const int& other) const
{
    return ID == other;
}

bool Appointment::operator==(const Appointment* other) const
{
    return ID == other->ID;
}

Doctor* Appointment::GetDoctor()
{
    return doctor;
}

Patient* Appointment::GetPatient()
{
    return patient;
}

bool Appointment::ComparePID(Patient* obj)
{
    if(obj->GetID() == patient->GetID())
    {
        return true;
    }

    return false;
}

int Appointment::GetID() const
{
    return ID;
}

void Appointment::RefundFee() const
{
    *patient += doctor->GetFee();
}
Appointment::~Appointment()
{
    doctor = nullptr;
    patient = nullptr;
}