#include"admin.h"
#include<iostream>


using namespace std;

Admin* Admin::Instance = nullptr;

Admin::Admin(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass) : Person(id,fname,lname,age,gender,contact,pass)
{
    cout << "In Admin Constructor " << endl;
    cout << "Out Admin Constructor " << endl;
}

Admin* Admin::Construct(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass)
{
    cout << "Admin Construct " << endl;
    if(!Instance)
    {
        Instance = new Admin(id,fname,lname,age,gender,contact,pass);
        
        return Instance;
    }

    cout << "Out Admin Constructor " << endl;
    return nullptr;
}

void Admin::SetPatients(Storage<Patient>* P)
{
    Patients = P;
}

void Admin::SetPerscriptions(Storage<Perscription>* Pers)
{
    Perscriptions = Pers;
}

void Admin::SetAppointments(Storage<Appointment>* a)
{
    Appointments = a;
}

void Admin::SetBills(Storage<Bill>* b )
{
    Bills = b;
}

void Admin::SetSecurityLog(Storage<SecurityLog>* S)
{
    SecurityBreach = S;
}

void Admin::SetDoctors(Storage<Doctor>* d)
{
    Doctors = d;
}
    
bool Admin::AddDoctors(const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const MyString& spec,const float& fee)    
{
    cout << "In Admin Add Doctors \n";
    if (Doctors->GetSize() > 100)
    {
        cout << "Doctors Cannot Be Added!!!!!" << endl;
        return 0;
    }
    else
    {
        (*Doctors)[Doctors->GetSize()] = new Doctor(Doctors->GetMaxSize(),fname,lname,age,gender,contact,pass,spec,fee);
        (*Doctors)++;
        return 1;
    }
    cout << "Out Admin Add Doctor " << endl;
    
}

bool Admin::AddPatient(const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const float& balance)
{
    if(Patients->GetSize() > 100)
    {
        cout << "Patients Cannot Be Added!!! No Beds Avalible\n";
        return 1;
    }
    else
    {
        (*Patients)[Patients->GetSize()] = new Patient(Patients->GetMaxSize(),fname,lname,age,gender,contact,pass,balance);
        (*Patients)++;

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

bool Admin::RemoveDoctor(const int& doctorId)
{
    Doctors->RemoveById(doctorId);
    cout << "Doctor Removed Successfully\n";

    return 1;
}

bool Admin::DischargePatient(const int& Pid)
{
    Patients->RemoveById(Pid);
    return 1;
}

int Admin::SavePerscription(Doctor* doctor,const int& appID,MyString Medicines[],const int& Medsize,const MyString& notes)
{
    int Aindex = Appointments->GetIndex(appID);
    Appointment* app = (*Appointments)[Aindex];
    Patient* patient = app->GetPatient();

    Perscription* Pers = nullptr;

    Pers = new Perscription(Perscriptions->GetMaxSize(),patient,doctor,app,Day::GetTodayDate(),Medicines,Medsize,notes);
    
    doctor->WritePerscription(Pers);
    patient->AddPerscription(Pers);

    (*Perscriptions)[Perscriptions->GetSize()] = Pers;
    (*Perscriptions)++;
    
    SortPerscriptionsAsending();

    return Pers->GetID();
}

int Admin::SaveAppointment(Patient* patient,Doctor* doctor,TimeSlot& time,Day& date)
{
    Appointment* app = nullptr;

    app = new Appointment(Appointments->GetMaxSize(),date,time,doctor,patient,"Pending");
    
    patient->Bookappointment(app);
    doctor->AddAppointment(app);
    (*Appointments)[Appointments->GetSize()] = app;
    (*Appointments)++;
    
    SortAppointmentsDescending();

    return app->GetID();
}

int Admin::SaveBill(Patient* patient,const int& Aid,Day& date,const float& amount)
{
    Bill* bill = nullptr;
    
    int Aindex = Appointments->GetIndex(Aid);
    Appointment* appointment = (*Appointments)[Aindex];
    
    bill = new Bill(Bills->GetMaxSize(),patient,appointment,amount,date,"Unpaid");

    patient->AddBill(bill);

    (*Bills)[Bills->GetSize()] = bill;
    (*Bills)++;
    
    return bill->GetID();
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
        if (Validator::ValidateToLowerString("unpaid", (*Bills)[i]->GetPaymentStatus()))
        {
            count++;
        }
    }
    
    return count;
}

int Admin::GetTotalSecurityBreaches() const
{
    return SecurityBreach->GetSize();
}

void Admin::SortAppointmentsDescending()
{
    for (int i = 1; i < Appointments->GetSize(); i++)
    {
        Day key1 = (*Appointments)[i]->GetDate();
        TimeSlot key2 = (*Appointments)[i]->GetTime();

        Appointment* item = (*Appointments)[i];

        int j = i - 1;
        
        while(j >= 0 && (((*Appointments)[j]->GetDate() == key1 && (*Appointments)[j]->GetTime() > key2) || (*Appointments)[j]->GetDate() > key1))
        {
            (*Appointments)[j + 1] = (*Appointments)[j];
            j--;
        }
        (*Appointments)[j + 1] = item;
    }
}

void Admin::SortPerscriptionsAsending()
{
    for (int i = 1; i < (*Perscriptions).GetSize(); i++)
    {
        Day key = (*Perscriptions)[i]->GetDate();
        Perscription* item = (*Perscriptions)[i];

        int j = i - 1;
        while(j >= 0 && ((*Perscriptions)[j]->GetDate() < key))
        {
            (*Perscriptions)[j + 1] = (*Perscriptions)[j];
            j--;
        }
        (*Perscriptions)[j + 1] = item;
    }
}

void Admin::Destroy()
{
    if(Instance)
    {
        delete Instance;
        Instance = nullptr;
    }    
}

Admin::~Admin()
{
    SecurityBreach = nullptr;
    Patients = nullptr;
    Doctors = nullptr;
    Bills = nullptr;
    Appointments = nullptr;
    Perscriptions = nullptr;    
}