#include"Doctor.h"
//#include"Time.h"

#include<iostream>

using namespace std;

Doctor::Doctor(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass, const MyString& specialization,const float& fee):Person(id,fname,lname,age,gender,contact,pass)   
{
    for (int i = 0; i < 8; i++)
    {
        AvalibleSlots[i] = new TimeSlot(i + 9,00);
        AvalibleSlots.IncrimentSize();
        Storage<TimeSlot>::IncreaseCount();
    }
    
    Specialization = specialization;
    fees = fee;
}

int Doctor::GetID() const
{
    return ID;
}

void Doctor::SetSpecialization(const MyString& sp)
{
    Specialization = sp;
}

MyString Doctor::GetSpecialization() const
{
    return Specialization;
}
int Doctor::GetFee() const
{
    return fees;
}
void Doctor::SetFee(const float& nfee)
{
    fees = nfee;
}
void Doctor::Display() const
{
    cout << "Doctor's ID : "<< ID << endl;
    cout << "Doctor's Name : ";
    name.Display();
    cout << "Specialization : "<< Specialization << endl;
    cout << "Fee " << fees << endl;
}
bool Doctor::AddAppointment(Appointment* app)
{   

    appointments[appointments.GetSize()] = app;
    appointments.IncrimentSize();
    RemoveSlots(app->GetTime());
    return 1;
    
}
bool Doctor::RemoveSlots(TimeSlot& time)
{
    for (int i = 0; i < AvalibleSlots.GetSize(); i++)
    {
        if (time == *AvalibleSlots[i])
        {
            delete AvalibleSlots[i];
            AvalibleSlots[i] = nullptr;

            for (int j = i; j < AvalibleSlots.GetSize() - 1; j++)
            {
                AvalibleSlots[j] = AvalibleSlots[j + 1];
            }

            AvalibleSlots.DecrementSize();
            AvalibleSlots[AvalibleSlots.GetSize()] = nullptr;
            return 1;
        }
        
    }
    return 0;
}

bool Doctor::CheckAvalibleSlot(const TimeSlot& requiredSlot,const Day& requireddate)
{
    for (int i = 0; i < appointments.GetSize(); i++)
    {
        if(appointments[i]->GetTime() == requiredSlot && appointments[i]->GetDate() == requireddate)
        {
            return 1;
        }
    }
    
    return 0;

}

ostream& operator<<(ostream& out,const Doctor& doctor)
{
    out << doctor.ID << ',' << doctor.GetFirstName() << ',' << doctor.GetLastName() << ',' << doctor.Age << ',' << doctor.Gender << ',' << doctor.PhoneNo << ',' << doctor.Password << ',' << doctor.Specialization << ',' << doctor.fees << endl;

    return out;
}

// MyString Doctor::UpdateDoctorRecord() const
// {
//     return to_string(ID) + ',' + GetFirstName() + ' ' + GetLastName() + ',' + to_string(Age) + ',' + Gender + ',' + PhoneNo + ',' + Specialization + ','  + Password + to_string(fees);
// }

bool Doctor::CheckPendingAppointments()
{
    for (int i = 0; i < appointments.GetSize(); i++)
    {
        if(Validator::ValidateToLowerString("pending",appointments[i]->GetAppointmentStatus().GetString()))
            return 1;
    }
    
    return 0;
}

bool Doctor::WritePerscription(Perscription* p)
{
    prescriptions[prescriptions.GetSize()] = p;
    prescriptions.IncrimentSize();
    return 1;
}

bool Doctor::login(const MyString& password)
{
    return Password == password;
}

bool Doctor::operator==(const Doctor& other) const
{
    return ID == other.ID;
}

Doctor::~Doctor()
{
    for (int i = 0; i < AvalibleSlots.GetSize(); i++)
    {
        delete AvalibleSlots[i];
    }
}

void Doctor::RemoveAppointment(Appointment* app)
{
    for (int i = 0; i < appointments.GetSize(); i++)
    {
        if (app == appointments[i])
        {
            appointments.ShiftData(i);
        }
        
    }
    
}

void Doctor::RemovePerscription(Perscription* pers)
{
    for (int i = 0; i < prescriptions.GetSize(); i++)
    {
        if(pers == prescriptions[i])
        {
            prescriptions.ShiftData(i);
        }
    }
    
}