#include"Prescription.h"
#include<iostream>

using namespace std;

Prescription::Prescription(const int& id,Patient* pat,Doctor* doc,Appointment* app,const Day& date,const MyString medicines[],const int& NoofMedicines,const MyString& notes ) : PrescriptionID(id),Notes(notes)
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

int Prescription::GetID() const
{
    return PrescriptionID;
}

Appointment* Prescription::GetAppointment()
{
    return appointment;
}

Doctor* Prescription::GetDoctor()
{
    return doctor;
}

Patient* Prescription::GetPatient()
{
    return patient;
}

bool Prescription::CompareDID(Doctor* obj)
{
    if(obj->GetID() == doctor->GetID())
    {
        return true;
    }

    return false;
}

ostream& operator<<(ostream& out,const Prescription& p)
{
    out << p.PrescriptionID << ',' << p.appointment->GetID() << ',' << p.patient->GetID() << ',' << p.doctor->GetID() << ',' << p.Date << ',' << p.GetMedicines() << ',' << p.Notes << endl;

    return out;
}

bool Prescription::ComparePID(Patient* obj)
{
    if(obj->GetID() == patient->GetID())
    {
        return true;
    }
    
    return false;
}

Day Prescription::GetDate() const
{
    return Date;
}

MyString Prescription::GetNotes() const
{
    return Notes;
}

int Prescription::GetNumberofMedicines() const
{
    return Medicines.GetSize();
}

MyString Prescription::GetMedicineByIndex(const int& index)
{
    return *Medicines[index];
}

MyString Prescription::GetMedicines() const
{
    MyString result;

    for (int i = 0; i < Medicines; i++)
    {
        result += *Medicines[i];

        if (i != Medicines.GetSize() - 1)
            result += ";";
    }

    return result;
}

bool Prescription::operator==(const Prescription& other) const
{
    return PrescriptionID == other.PrescriptionID;
}

bool Prescription::operator==(const int& id) const
{
    return id == PrescriptionID;
} 

bool operator==(const int& id ,const Prescription& other)
{
    return id == other.PrescriptionID;
}
    
bool Prescription::operator==(const Prescription* pers) const
{
    return PrescriptionID == pers->PrescriptionID;
}

Prescription::~Prescription()
{
    Medicines.DeleteAll();
    appointment = nullptr;
    patient = nullptr;
    doctor = nullptr;
}