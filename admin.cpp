#include"admin.h"
#include<iostream>


using namespace std;

int Admin::count = 0;

Admin::Admin(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass) : Person(id,fname,lname,age,gender,contact,pass)
{
    cout << "In Admin Constructor " << endl;
    count++;
    cout << "Out Admin Constructor " << endl;

}
Admin* Admin::Construct(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass)
{
    cout << "Admin Construct " << endl;
    if(count == 0)
    {
        static Admin* admin = new Admin(id,fname,lname,age,gender,contact,pass);
        
        return admin;
    }

    cout << "Out Admin Constructor " << endl;
    return nullptr;
}
bool Admin::AddDoctors(Storage<Doctor*>& doctors,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const MyString& spec,const float& fee)    
{
    cout << "In Admin Add Doctors \n";
    if (doctors.GetSize() > 100)
    {
        cout << "Doctors Cannot Be Added!!!!!" << endl;
        return 0;
    }
    else
    {
        doctors[doctors.GetSize()] = new Doctor(Storage<Doctor*>::GetCount(),fname,lname,age,gender,contact,pass,spec,fee);
        doctors.IncrimentSize();
        Storage<Doctor*>::IncreaseCount();
        return 1;
    }
    cout << "Out Admin Add Doctor " << endl;
    
}

bool Admin::AddPatient(Storage<Patient*>& patients,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const float& balance)
{
    if(patients.GetSize() > 100)
    {
        cout << "Patients Cannot Be Added!!! No Beds Avalible\n";
        return 1;
    }
    else
    {
        patients[patients.GetSize()] = new Patient(Storage<Patient*>::GetCount(),fname,lname,age,gender,contact,pass,balance);
        patients.IncrimentSize();
        Storage<Patient*>::IncreaseCount();
        return 0;
    }
}

bool Admin::login(const MyString& password) 
{
    return Password == password;
}
void Admin::Display() const
{
    cout << "Admin ID : " << ID << endl;
}
bool Admin::RemoveDoctor(const Doctor* doctor)
{
    for (int i = 0; i < Appointments->GetSize(); i++)
    {
        if((*Appointments)[i]->GetDoctor() == doctor && !Validator::ValidateToLowerString("Done",(*Appointments)[i]->GetAppointmentStatus().GetString()))
            (*Appointments)[i]->SetAppointmentStatus("Cancelled");

        if((*Perscriptions)[i]->GetDoctor() == doctor)
            Perscriptions->RemoveById((*Perscriptions)[i]->GetID());
    }
    return 1;
    cout << "Doctor Removed Successfully\n";
}
bool Admin::DischargePatient(const Patient* patient)
{
    for (int i = 0; i < Appointments->GetSize(); i++)
    {
        if((*Appointments)[i]->GetPatient() == patient)
        {
            (*Appointments)[i]->GetDoctor()->RemoveAppointmentofPatient(patient);
            (*Appointments)[i]->SetAppointmentStatus("Cancelled");
        }
    }
    for (int i = 0; i < Perscriptions->GetSize(); i++)
    {
        if((*Perscriptions)[i]->GetPatient() == patient)
        {
            (*Perscriptions)[i]->GetDoctor()->RemovePerscriptionofPatient(patient);
            Perscriptions->RemoveById((*Perscriptions)[i]->GetID());
        }
    }
    for (int i = 0; i < Bills->GetSize(); i++)
    {
        if((*Bills)[i]->GetPatient() == patient)
            Bills->RemoveById((*Bills)[i]->GetID());
    }
    
    return 1;
}
ostream& operator<<(ostream& out,const Admin& admin)
{
    out << admin.ID << ',' << admin.GetName() << ',' <<  admin.Age << ',' << admin.Gender << ',' << admin.PhoneNo << ',' <<  admin.Password;
    return out; 
}

int Admin::GetTotalAppointmentsToday() const
{
    int count = 0;
    for (int i = 0; i < Appointments->GetSize(); i++)
    {
        if ((*Appointments)[i]->GetDate() == Day::GetTodayDate())
        {
            count++;
        }
    }
    
    return count;
}

int Admin::GetUnpaidBillsCount() const
{
    int count = 0;
    for (int i = 0; i < Bills->GetSize(); i++)
    {
        if (Validator::ValidateToLowerString("unpaid", (*Bills)[i]->GetPaymentStatus().GetString()))
        {
            count++;
        }
    }
    
    return count;
}

Admin::~Admin()
{
    
}