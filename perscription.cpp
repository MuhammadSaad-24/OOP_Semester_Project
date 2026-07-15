#include"perscription.h"
#include<iostream>

using namespace std;

Perscription::Perscription(const int& id,Patient* pat,Doctor* doc,Appointment* app,const Day& date,const MyString medicines[],const int& NoofMedicines,const MyString& notes ) : PerscriptionID(id),Notes(notes)
{
    patient = pat;
    doctor = doc;
    appointment = app;
    Date = date;

    for (int i = 0; i < NoofMedicines; i++) // Assuming a maximum of 10 medicines
    {         
        Medicines[i] = new MyString(medicines[i]);
        Medicines++;

    }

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
    out << p.PerscriptionID << ',' << p.appointment->GetID() << ',' << p.patient->GetID() << ',' << p.doctor->GetID() << ',' << p.Date << ',' << p.GetMedicines() << ',' << p.Notes << endl;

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

int Perscription::GetNumberofMedicines() const
{
    return Medicines.GetSize();
}

MyString Perscription::GetMedicineByIndex(const int& index)
{
    return *Medicines[index];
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

Perscription::~Perscription()
{
    appointment = nullptr;
    patient = nullptr;
    doctor = nullptr;
}