#ifndef ADMIN
#define ADMIN

#include"Person.h"
#include"Patient.h"
#include"Doctor.h"
#include"perscription.h"
#include"Template.h"
#include"Validator.h"
#include"InvalidInputException.h"
#include"HospitalException.h"
#include"SlotUnavailableException.h"
#include"InsufficientFundsException.h"
#include"MyString.h"
#include"bill.h"
#include"SecurityLog.h"
#include"appointment.h"
#include"GUI.h"

class SecurityLog;

class Admin : public Person
{
    static int count;
    Storage<Doctor*>* Doctors;
    Storage<Patient*>* Patients;
    Storage<Appointment*>* Appointments;
    Storage<Bill*>* Bills;
    Storage<Perscription*>* Perscriptions;
    Storage<SecurityLog*>* SecurityBreach;
    Admin(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& phoneno,const MyString& pass);
public:
    Admin* Construct(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& password);
    void Display() const override;
    bool login(const MyString& password) override;
    bool AddDoctors(Storage<Doctor*>& doctors,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const MyString& spec,const float& fee);
    bool RemoveDoctor(const Doctor*);
    bool DischargePatient(const Patient*);
    bool AddPatient(Storage<Patient*>& patients,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const float& balance);
    friend ostream& operator<<(ostream& out,const Admin*&);
    int GetTotalAppointmentsToday() const;
    int GetUnpaidBillsCount() const;
    ~Admin();
};

#endif