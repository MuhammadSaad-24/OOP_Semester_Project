#include"perscription.h"
#include<iostream>

using namespace std;

Perscription::Perscription(const int& id,Patient* pat,Doctor* doc,Appointment* app,const Day& date,const MyString medicines[],const MyString& notes ) : PerscriptionID(id)
{
    patient = pat;
    doctor = doc;
    appointment = app;
    Date = date;

    for (int i = 0; i < 10; i++) // Assuming a maximum of 10 medicines
    {         
        if(medicines[i].GetSize() == 0) // Assuming an empty MyString indicates no more medicines
            break;
        
        Medicines[i] = new MyString(medicines[i]);
        Medicines.IncrimentSize();
        Medicines.IncreaseCount();
    }
    
    for (int i = 0; i < Medicines.GetSize(); i++)
    {
        *Medicines[i] = medicines[i];
    }

    Notes = notes;
}

int Perscription::GetID() const
{
    return PerscriptionID;
}
Appointment* Perscription::GetAppointment()
{
    return appointment;
}
Doctor* Perscription::GetDoctor()
{
    return doctor;
}
Patient* Perscription::GetPatient()
{
    return patient;
}
bool Perscription::CompareDID(Doctor* obj)
{
    if(obj->GetID() == doctor->GetID())
    {
        return true;
    }

    return false;
}
ostream& operator<<(ostream& out,const Perscription& p)
{
    out << p.PerscriptionID << ',' << p.patient->GetID() << ',' << p.doctor->GetID() << ',' << p.appointment->GetID() << ',' << p.Date << ',' ;

    for (int i = 0; i < p.Medicines.GetSize(); i++)
    {
        if(p.Medicines.GetSize() != i - 1)
            out << *p.Medicines[i] << ';';
        else
            out << *p.Medicines[i];
    }
    out << ',' << p.Notes;

    return out;
}
bool Perscription::ComparePID(Patient* obj)
{
    if(obj->GetID() == patient->GetID())
    {
        return true;
    }
    
    return false;
}

Day Perscription::GetDate() const
{
    return Date;
}

MyString Perscription::GetNotes() const
{
    return Notes;
}

MyString Perscription::GetMedicines() const
{
    MyString result;
    for (int i = 0; i < Medicines.GetSize(); i++)
    {
        result += *Medicines[i];
        if (i != Medicines.GetSize() - 1)
            result += ";";
    }
    return result;
}

bool Perscription::operator==(const Perscription* pers) const
{
    return PerscriptionID == pers->PerscriptionID;
}