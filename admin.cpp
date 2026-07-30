#include"admin.h"
#include<iostream>


using namespace std;

Admin* Admin::Instance = nullptr;

Admin::Admin(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass) : Person(id,fname,lname,age,gender,contact,pass)
{
    cout << "In Admin Constructor " << endl;
    TodayRevenue = 0;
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

void Admin::SetPrescriptions(Storage<Prescription>* Pers)
{
    Prescriptions = Pers;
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
    if (*Doctors > 100)
    {
        cout << "Doctors Cannot Be Added!!!!!" << endl;
        return 0;
    }
    else
    {
        Doctor* doc = new Doctor(Doctors->GetMaxSize(),fname,lname,age,gender,contact,pass,spec,fee);
        Doctors->Add(doc);
        return 1;
    }
    cout << "Out Admin Add Doctor " << endl;
    
}

bool Admin::AddPatient(const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const float& balance)
{
    if(*Patients > 100)
    {
        cout << "Patients Cannot Be Added!!! No Beds Avalible\n";
        return 1;
    }
    else
    {
        Patient* pat = new Patient(Patients->GetMaxSize(),fname,lname,age,gender,contact,pass,balance);
        Patients->Add(pat);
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
    Doctors->DeleteById(doctorId);
    cout << "Doctor Removed Successfully\n";

    return 1;
}

bool Admin::DischargePatient(const int& Pid)
{
    Patients->DeleteById(Pid);
    return 1;
}

int Admin::SavePrescription(Doctor* doctor,const int& appID,MyString Medicines[],const int& Medsize,const MyString& notes)
{
    int Aindex = Appointments->GetIndex(appID);
    Appointment* app = (*Appointments)[Aindex];
    Patient* patient = app->GetPatient();

    Prescription* Pers = nullptr;

    Pers = new Prescription(Prescriptions->GetMaxSize(),patient,doctor,app,Day::GetTodayDate(),Medicines,Medsize,notes);
    
    doctor->WritePrescription(Pers);
    patient->AddPrescription(Pers);

    (*Prescriptions).Add(Pers);
    
    SortPrescriptionsAsending();

    return Pers->GetID();
}

int Admin::SaveAppointment(Patient* patient,Doctor* doctor,TimeSlot& time,Day& date)
{
    Appointment* app = nullptr;

    app = new Appointment(Appointments->GetMaxSize(),date,time,doctor,patient,"Pending");
    
    patient->Bookappointment(app);
    doctor->AddAppointment(app);

    Appointments->Add(app);
    
    SortAppointmentsDescending();

    return app->GetID();
}

bool Admin::CancelAppointment(Patient* Pat,const int& Aid)
{
    Pat->CancelAppointment(Aid);

    int aindex = Appointments->GetIndex(Aid);
    Appointment* app = (*Appointments)[aindex];

    for(int i = 0;i < *Bills;i++)
    {
        if((*Bills)[i]->GetAppointment() == app)
        {
            Bills->DeleteByIndex(i);
        }
    }

    Appointments->DeleteByIndex(aindex);
}

int Admin::SaveBill(Patient* patient,const int& Aid,Day& date,const float& amount)
{
    Bill* bill = nullptr;
    
    int Aindex = Appointments->GetIndex(Aid);
    Appointment* appointment = (*Appointments)[Aindex];
    
    bill = new Bill(Bills->GetMaxSize(),patient,appointment,amount,date,"Unpaid");

    patient->AddBill(bill);

    Bills->Add(bill);

    TodayRevenue += bill->GetAmount();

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
    for (int i = 0; i < *Appointments; i++)
    {
        if ((*Appointments)[i]->GetDate() == Day::GetTodayDate())
        {
            count++;
        }
    }
    
    return count;
}

int Admin::GetPatientUnpaidBillsCount(Patient* p)
{
    int PatientUnpaidBillsCount = 0;

    for(int i = 0; i < *Bills;i++)
    {
        if(Validator::ValidateToLowerString("unpaid",(*Bills)[i]->GetPaymentStatus()) && p == (*Bills)[i]->GetPatient())
        {
            PatientUnpaidBillsCount++;
        }
    }

    return PatientUnpaidBillsCount;

}

int Admin::GetUnpaidBillsCount() const
{
    int count = 0;
    for (int i = 0; i < *Bills; i++)
    {
        if (Validator::ValidateToLowerString("unpaid", (*Bills)[i]->GetPaymentStatus()))
        {
            count++;
        }
    }
    
    return count;
}

float Admin::GetTodayRevenue()
{
    return TodayRevenue;
}

int Admin::GetAppointmentCountByStatus(const char* status)
{
    int Count = 0;

    for(int i = 0;i < *Appointments;i++)
    {
        if(Validator::ValidateToLowerString(status,(*Appointments)[i]->GetAppointmentStatus()))
        {
            Count++;
        }
    }

    return Count;
}

int Admin::GetDoctorAppointmentCount(Doctor* d, const char* status)
{
    int Count = 0;

    for(int i = 0;i < *Appointments;i++)
    {
        if(Validator::ValidateToLowerString(status,(*Appointments)[i]->GetAppointmentStatus()) && (*Appointments)[i]->GetDoctor() == d)
        {
            Count++;
        }
    }

    return Count;
}

float Admin::GetPatientTotalOwed(Patient* p)
{
    float PatientUnpaidBillsAmount = 0;

    for(int i = 0; i < *Bills;i++)
    {
        if(Validator::ValidateToLowerString("unpaid",(*Bills)[i]->GetPaymentStatus()) && p == (*Bills)[i]->GetPatient())
        {
            PatientUnpaidBillsAmount += (*Bills)[i]->GetAmount();
        }
    }

    return PatientUnpaidBillsAmount;
}

Storage<Patient>* Admin::GetPatientsWithUnpaidBills()
{
    Storage<Patient>* PatientsWithUnpaidBills = new Storage<Patient>;

    for(int i = 0; i < *Bills;i++)
    {
        if(Validator::ValidateToLowerString("unpaid",(*Bills)[i]->GetPaymentStatus()))
        {
            if(!PatientsWithUnpaidBills->GetIndex((*Bills)[i]->GetPatient()->GetID()))
            {
                (*PatientsWithUnpaidBills)[PatientsWithUnpaidBills->GetSize()] = (*Bills)[i]->GetPatient();
                (*PatientsWithUnpaidBills)++;    
            }
        }
    }

    return PatientsWithUnpaidBills;
}

Storage<Doctor>*  Admin::GetDoctors()
{
    return Doctors;
}
    
int Admin::GetTotalSecurityBreaches() const
{
    return SecurityBreach->GetSize();
}

void Admin::SortAppointmentsDescending()
{
    for (int i = 1; i < *Appointments; i++)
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

void Admin::SortPrescriptionsAsending()
{
    for (int i = 1; i < (*Prescriptions); i++)
    {
        Day key = (*Prescriptions)[i]->GetDate();
        Prescription* item = (*Prescriptions)[i];

        int j = i - 1;
        while(j >= 0 && ((*Prescriptions)[j]->GetDate() < key))
        {
            (*Prescriptions)[j + 1] = (*Prescriptions)[j];
            j--;
        }
        (*Prescriptions)[j + 1] = item;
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
    Prescriptions = nullptr;    
}