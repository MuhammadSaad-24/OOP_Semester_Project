#include"Doctor.h"
//#include"Time.h"

#include<iostream>

using namespace std;

Doctor::Doctor(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass, const MyString& specialization,const float& fee):Person(id,fname,lname,age,gender,contact,pass)   
{   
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

void Doctor::SetPassword(const MyString& pass)
{
    Password = pass;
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

Storage<Appointment>* Doctor::GetMyAppointments()
{
    return &appointments;
}

Appointment* Doctor::GetAppointmentByID(const int& ID) const
{
    int Aindex = appointments.GetIndex(ID);
    if(Aindex)
        return appointments[Aindex];

    return nullptr;
}

Prescription* Doctor::GetPrescriptionByID(const int& ID) const
{
    int Pindex = prescriptions.GetIndex(ID);
    if(Pindex)
        return prescriptions[Pindex];

    return nullptr;
}

void Doctor::ChekAppointmentByID(const int& ID)
{
    if(!Validator::ValidateIDinData(ID,appointments))
        throw Invalidinput("Appointment Does Not Exist");
    
}

bool Doctor::AddAppointment(Appointment* app)
{   
    appointments.Add(app);
    
    return 1; 
}

ostream& operator<<(ostream& out,const Doctor& doctor)
{
    out << doctor.ID << ',' << doctor.GetFirstName() << ' ' << doctor.GetLastName() << ',' << doctor.Age << ',' << doctor.Gender << ',' << doctor.PhoneNo << ',' << doctor.Password << ',' << doctor.Specialization << ',' << doctor.fees << endl;

    return out;
}

bool Doctor::operator==(const Doctor* other) const
{
    return ID == other->ID;
}

bool operator==(const int& other,const Doctor& o)
{
    return o.ID == other;
}

bool Doctor::operator==(const int& other) const
{
    return ID == other;
}

bool Doctor::CheckPendingAppointments()
{
    for (int i = 0; i < appointments; i++)
    {
        if(Validator::ValidateToLowerString("pending",appointments[i]->GetAppointmentStatus()))
            return 1;
    }
    
    return 0;
}

bool Doctor::WritePrescription(Prescription* p)
{
    prescriptions.Add(p);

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
    prescriptions.RemoveAll();
    appointments.RemoveAll();
}

void Doctor::CancelAppointment(const int& Aid)
{
    int Aindex = appointments.GetIndex(Aid);
    appointments.ShiftData(Aindex);
}

void Doctor::RemovePrescription(const int& PersID)
{
    int PersIndex = prescriptions.GetIndex(PersID);
    prescriptions.ShiftData(PersIndex);
}

bool Doctor::IsSlotBooked(const TimeSlot& slot, const Day& day)
{
    for (int i = 0; i < appointments; i++)
    {
        Appointment* app = appointments[i];

        // check same doctor, same day, same time
        if (app->GetDate() == day && app->GetTime() == slot)
        {
            return 1;
        }
    }

    return 0;
}

Storage<TimeSlot>* Doctor::GetAvailableSlotsofDay(const Day& date)
{
    Storage<TimeSlot>* AvailableSlots = new Storage<TimeSlot>;
    
    for (int i = 0; i < 8; i++)
    {
        (*AvailableSlots)[i] = new TimeSlot(i + 9,00);
        (*AvailableSlots)++;
    }

    for (int i = 0; i < *AvailableSlots; i++)
    {
        if(IsSlotBooked(*(*AvailableSlots)[i],date))
        {
            AvailableSlots->DeleteByIndex(i);
            i--;
        }
    }
    
    return AvailableSlots;
}