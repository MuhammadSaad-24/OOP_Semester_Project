#include"Patient.h"
#include<iostream>
#include <SFML/Graphics.hpp>

using namespace sf;
using namespace std;

Patient::Patient(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& phoneno,const MyString& pass,const float& bal): Person(id,fname,lname,age,gender,phoneno,pass)
{
    balance = bal;
}

bool Patient::Bookappointment(Appointment* app)
{
    appointment.Add(app);

    return true;
}
float& Patient::operator-=(const float& fees)
{
    balance -= fees;
    cout << balance << endl;
    return balance;
}

void Patient::SetBalance(const float& newbalance)
{
    balance = newbalance;
}
bool Patient::CancelAppointment(const int& Aid)
{
    bool flag = false;

    int Aindex = appointment.GetIndex(Aid);

    Appointment* app = appointment[Aindex];
    
    app->CancelAppointment();
    
    for(int i = 0;i < bills;i++)
    {
        if(bills[i]->GetAppointment() == app && !Validator::ValidateToLowerString("unpaid",bills[i]->GetPaymentStatus()))
        {
            app->RefundFee();
            flag = true;
        }
    }

    return flag;
}
bool Patient::CheckPendingAppointments() const
{
    bool flag = 0;

    for (int i = 0; i < appointment; i++)
    {
        if (Validator::ValidateToLowerString("pending",appointment[i]->GetAppointmentStatus()))
        {
            appointment[i]->DisplayAppointment();
            flag = 1;
        }   
    }

    return flag;
}

Storage<Appointment>* Patient::GetMyAppointments()
{
    return &appointment;
}

Storage<Prescription>* Patient::GetMyPrescriptions()
{
    return &Prescriptions;
}

Storage<Bill>* Patient::GetMyBills()
{
    return &bills;
}

Appointment* Patient::GetAppointmentByID(const int& ID)
{
    int Aindex = appointment.GetIndex(ID);
    return appointment[Aindex]; 
}

Prescription* Patient::GetPrescriptionByID(const int& ID)
{
    int Pindex = Prescriptions.GetIndex(ID);
    return Prescriptions[Pindex];
}

Bill* Patient::GetBillByID(const int& ID)
{
    int Bindex = bills.GetIndex(ID);
    return bills[Bindex];
}

bool Patient::CheckUnpaidBills() const
{
    bool flag = 0;

    for (int i = 0; i < appointment; i++)
    {
        if (Validator::ValidateToLowerString("Unpaid",bills[i]->GetPaymentStatus().GetString()))
        {
            appointment[i]->DisplayAppointment();
            flag = 1;
        }   
    }

    return flag;
}

ostream& operator<<(ostream& out,const Patient& patient)
{
    out << patient.ID << ',' << patient.GetName() << ',' << patient.Age << ',' << patient.Gender << ',' << patient.PhoneNo << ',' << patient.Password << ',' << patient.balance << endl;
    
    return out;
}

float& Patient::operator+=(const float& amount)
{
    balance += amount;
    cout << balance << endl;
    return balance; 
}

bool operator==(const Patient& p1,const Patient& p2)
{
    return p1.ID == p2.ID;
}

bool Patient::operator==(const int& id)
{
    return ID == id;
}

bool Patient::operator==(const Patient* other)
{
    return ID == other->ID;
}

bool operator==(const int& id,const Patient& P)
{
    return P.ID == id;
}
    
bool Patient::login(const MyString& password)
{
    if(Password == password)
    {
        cout << "Login successful. Welcome, " << GetName() << "!" << endl;      
        return true;
    }
    else
    {
        cout << "Login failed. Please check your credentials." << endl;
        return false;
    }

}

void Patient::Display() const
{
    cout << "Patient ID : "<< ID << endl;
    cout << "Patient Name : ";
    cout << GetName() << endl;
    cout << "Age : " << Age << endl;
    cout << "Gender : " << Gender << endl;
    cout << "Phone No : " << PhoneNo << endl;
    cout << "Balance : " << balance << endl;
}

void Patient::AddBill(Bill*& bill)
{
    bills.Add(bill);
}

void Patient::PayBill(Bill*& bill)
{
    balance -= bill->GetAmount();
    bill->SetPaymentStatus("Paid");
}

void Patient::AddPrescription(Prescription* pers)
{
    Prescriptions.Add(pers);
}

void Patient::RemoveBill(const int& Bid)
{
    bills.DeleteById(Bid);
}
void Patient::RemovePrescription(const int& Pid)
{
    Prescriptions.DeleteByIndex(Pid);
}

Patient::~Patient()
{
    Prescriptions.RemoveAll();
    bills.RemoveAll();
    appointment.RemoveAll();
}