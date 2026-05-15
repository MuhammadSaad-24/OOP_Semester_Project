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
    appointment.IncrimentSize();

    return true;
}
float& Patient::operator-=(const float& fees)
{
    balance -= fees;
    cout << balance << endl;
    return balance;
}
bool Patient::CancelAppointment(const int& Aid)
{
    bool flag = 0;
    int Aindex = appointment.GetIndex(Aid);

    if(Aindex == -1 || !(appointment[Aindex]->GetPatient() == this) && Validator::ValidateToLowerString("pending",appointment[Aindex]->GetAppointmentStatus().GetString()))
    {
        cout << "Invalid Appointment ID or appointment is not pending." << endl;
        return 0;
    }
    else
    {
        appointment[Aindex]->CancelAppointment();
        return 1;
    }
    
}
bool Patient::DisplayPendingAppointments() const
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

void Patient::AddBill(Bill*& bill)
{
    bills[bills.GetSize()] = bill;
    bills.IncrimentSize();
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

bool Patient::PayBill(Bill*& bill)
{
    if (balance >= bill->GetAmount())
    {
        balance -= bill->GetAmount();
        bill->SetPaymentStatus("Paid");
        cout << "Bill paid successfully. Remaining Balance: " << balance << endl;
        return true;
    }
    else
    {
        cout << "Insufficient balance to pay the bill." << endl;
        return false;
    }
}