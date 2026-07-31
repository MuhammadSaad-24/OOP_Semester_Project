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
class Prescription;

class Patient : public Person
{
private:
    Storage<Appointment> appointment;
    Storage<Bill> bills;
    Storage<Prescription> Prescriptions;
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
    bool CancelAppointment(const int& Aid);//the return type will determine weather to refund fee or not
    bool CheckPendingAppointments() const;
    void RemoveBill(const int& Bid);
    void AddBill(Bill*&);
    void PayBill(Bill*&);
    bool CheckUnpaidBills() const;
    void AddPrescription(Prescription*);
    void RemovePrescription(const int& Pid);
    
    Storage<Prescription>* GetMyPrescriptions();
    Storage<Bill>* GetMyBills();
    Storage<Appointment>* GetMyAppointments();
    Prescription* GetPrescriptionByID(const int&);
    Bill* GetBillByID(const int&);
    Appointment* GetAppointmentByID(const int&);

    friend ostream& operator<<(ostream&,const Patient&);
    bool operator==(const int&);
    bool operator==(const Patient*);
    friend bool operator==(const int&,const Patient&);
    friend bool operator==(const Patient&,const Patient&);
    float& operator-=(const float&);
    float& operator+=(const float&);

    ~Patient();
};

#endif

