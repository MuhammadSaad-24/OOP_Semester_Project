#ifndef DOCTOR
#define DOCTOR

#include"Person.h"
#include"Time.h"
#include"Template.h"
#include"Date.h"
#include"appointment.h"
#include"perscription.h"
//#include"Patient.h"
#include<iostream>
using namespace std;

class Patient;
class Appointment;
class Perscription;

class Doctor : public Person
{
private:
    //const int DoctorID;
    Storage<Appointment> appointments;
    Storage<Perscription> prescriptions;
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
    Perscription* GetPerscriptionByID(const int&) const;
    void ChekAppointmentByID(const int& Aid);
    bool AddAppointment(Appointment*);
    bool CheckPendingAppointments();
    void RemoveAppointmentofPatient(const Patient*);
    void RemovePerscriptionofPatient(const Patient*);
    friend ostream& operator<<(ostream&,const Doctor&);
    bool WritePerscription(Perscription*);
    bool IsSlotBooked(const TimeSlot& slot,const Day& day);
    Storage<TimeSlot>* GetAvailableSlotsofDay(const Day&);
    bool login(const MyString& password) override;
    bool operator==(const Doctor& other) const;
    ~Doctor();
};

#endif
