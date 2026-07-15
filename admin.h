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
    static Admin* Instance;
    Storage<Doctor>* Doctors;
    Storage<Patient>* Patients;
    Storage<Appointment>* Appointments;
    Storage<Bill>* Bills;
    Storage<Perscription>* Perscriptions;
    Storage<SecurityLog>* SecurityBreach;
    Admin(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& phoneno,const MyString& pass);
public:
    static Admin* Construct(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& password);
    static void Destroy();
    void Display() const override;
    bool login(const MyString& password) override;
    bool AddDoctors(const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const MyString& spec,const float& fee);
    bool RemoveDoctor(const int&);
    bool DischargePatient(const int&);
    bool AddPatient(const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& contact,const MyString& pass,const float& balance);
    friend ostream& operator<<(ostream& out,const Admin&);
    int SavePerscription(Doctor*,const int& AppID,MyString Medicens[],const int& medsize,const MyString& Notes);
    int SaveAppointment(Patient*,Doctor*,TimeSlot&,Day&);
    int SaveBill(Patient*,const int&,Day&,const float&);
    int GetTotalAppointmentsToday() const;
    int GetUnpaidBillsCount() const;
    int GetTotalSecurityBreaches() const;
    void SetPerscriptions(Storage<Perscription>*);
    void SetAppointments(Storage<Appointment>*);
    void SetBills(Storage<Bill>*);
    void SetSecurityLog(Storage<SecurityLog>*);
    void SetDoctors(Storage<Doctor>*);
    void SetPatients(Storage<Patient>*);
    void SortAppointmentsAscending();
    void SortPerscriptionsDesending();
    ~Admin();
};

#endif