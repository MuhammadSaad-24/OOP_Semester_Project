#ifndef PATIENT
#define PATIENT

#include"Person.h"
//#include"Doctor.h"
#include"appointment.h"
#include"Template.h"
#include"MyString.h"
#include"bill.h"
#include<iostream>
using namespace std;

class Doctor;
class Appointment;
class Bill;

class Patient : public Person
{
private:
    Storage<Appointment> appointment;
    Storage<Bill> bills;
    Storage<Perscription> perscriptions;
    float balance;
public:
    Patient(const int& id ,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const float& balance);
    inline float& GetBalance()
    {
        return balance;//inline functions has to be called in header files
    }
    void PatientMenu();
    void SetBalance(const float&);
    bool Bookappointment(Appointment*);
    bool CancelAppointment(const int&);
    float& operator-=(const float&);
    float& operator+=(const float&);
    bool DisplayPendingAppointments() const;//if none pending it will return 0
    bool CheckPendingAppointments() const;
    bool CheckUnpaidBills() const;
    bool login(const MyString& password) override;
    void Display() const override;
    friend ostream& operator<<(ostream&,const Patient&);
    friend bool operator==(const Patient&,const Patient&);
    void AddBill(Bill*&);
    bool PayBill(Bill*&);
    void AddPerscription(Perscription*&);
};

#endif

