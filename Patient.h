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
class Perscription;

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

    bool login(const MyString& password) override;
    void Display() const override;
    void SetBalance(const float&);
    bool Bookappointment(Appointment*);
    bool CancelAppointment(const int& Aid);
    bool CheckPendingAppointments() const;
    void RemoveBill(const int& Bid);
    void AddBill(Bill*&);
    void PayBill(Bill*&);
    bool CheckUnpaidBills() const;
    void AddPerscription(Perscription*);
    void RemovePerscription(const int& Pid);
    
    Storage<Perscription>* GetMyPerscriptions();
    Storage<Bill>* GetMyBills();
    Storage<Appointment>* GetMyAppointments();
    Perscription* GetPerscriptionByID(const int&);
    Bill* GetBillByID(const int&);
    Appointment* GetAppointmentByID(const int&);

    friend ostream& operator<<(ostream&,const Patient&);
    friend bool operator==(const Patient&,const Patient&);
    float& operator-=(const float&);
    float& operator+=(const float&);

    ~Patient();
};

#endif

