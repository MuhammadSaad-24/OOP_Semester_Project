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
    appointment[appointment.GetSize()] = app;
    (appointment)++;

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
    int Aindex = appointment.GetIndex(Aid);

    appointment[Aindex]->CancelAppointment();
    
    return 1;
}
bool Patient::CheckPendingAppointments() const
{
    bool flag = 0;

    for (int i = 0; i < appointment.GetSize(); i++)
    {
        if (Validator::ValidateToLowerString("pending",appointment[i]->GetAppointmentStatus().GetString()))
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

Storage<Perscription>* Patient::GetMyPerscriptions()
{
    return &perscriptions;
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

Perscription* Patient::GetPerscriptionByID(const int& ID)
{
    int Pindex = perscriptions.GetIndex(ID);
    return perscriptions[Pindex];
}

Bill* Patient::GetBillByID(const int& ID)
{
    int Bindex = bills.GetIndex(ID);
    return bills[Bindex];
}

bool Patient::CheckUnpaidBills() const
{
    bool flag = 0;

    for (int i = 0; i < appointment.GetSize(); i++)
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
    bills[bills.GetSize()] = bill;
    bills++;
}

void Patient::PayBill(Bill*& bill)
{
    balance -= bill->GetAmount();
    bill->SetPaymentStatus("Paid");
}

void Patient::AddPerscription(Perscription* pers)
{
    perscriptions[perscriptions.GetSize()] = pers;
    perscriptions++;
}

void Patient::RemoveBill(const int& Bid)
{
    int Bindex = bills.GetIndex(Bid);
    bills.ShiftData(Bid);
}
void Patient::RemovePerscription(const int& Pid)
{
    int Pindex = perscriptions.GetIndex(Pid);
    perscriptions.ShiftData(Pindex);
}

Patient::~Patient()
{
    perscriptions.RemoveAll();
    bills.RemoveAll();
    appointment.RemoveAll();
}