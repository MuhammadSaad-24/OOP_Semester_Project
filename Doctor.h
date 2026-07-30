#ifndef DOCTOR
#define DOCTOR

#include"Person.h"
#include"Time.h"
#include"Template.h"
#include"Date.h"
#include"appointment.h"
#include"Prescription.h"
//#include"Patient.h"
#include<iostream>
using namespace std;

class Patient;
class Appointment;
class Prescription;

class Doctor : public Person
{
private:
    //const int DoctorID;
    Storage<Appointment> appointments;
    Storage<Prescription> prescriptions;
    MyString Specialization;
    float fees;
public:
    Doctor(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender, const MyString& contact,const MyString& pass, const MyString& specialization,const float& fee);
    int GetID() const;
    void SetPassword(const MyString&);
    void SetSpecialization(const MyString&);
    MyString GetSpecialization() const;
    int GetFee() const;
    void SetFee(const float&);
    void Display() const override;
    Storage<Appointment>* GetMyAppointments();
    Appointment* GetAppointmentByID(const int&) const;
    Prescription* GetPrescriptionByID(const int&) const;
    void ChekAppointmentByID(const int& Aid);
    bool AddAppointment(Appointment*);
    bool CheckPendingAppointments();
    void CancelAppointment(const int& Aid);
    void RemovePrescription(const int& Persid);
    friend ostream& operator<<(ostream&,const Doctor&);
    bool WritePrescription(Prescription*);
    bool IsSlotBooked(const TimeSlot& slot,const Day& day);
    Storage<TimeSlot>* GetAvailableSlotsofDay(const Day&);
    bool login(const MyString& password) override;
    bool operator==(const Doctor& other) const;
    bool operator==(const Doctor* other) const;
    friend bool operator==(const int& ,const Doctor&);
    bool operator==(const int& other) const;

    ~Doctor();
};

#endif
