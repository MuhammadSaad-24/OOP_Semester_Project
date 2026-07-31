#ifndef APPOINTMENT
#define APPOINTMENT

#include"Date.h"
#include"Time.h"
#include"Validator.h"
#include"HospitalException.h"
#include"InvalidInputException.h"
//#include"SlotUnavailableException.h"
#include"Patient.h"
#include"Doctor.h"
#include"InsufficientFundsException.h"
#include"bill.h"

class Doctor;
class Patient;

class Appointment
{
    const int ID;
    Doctor* doctor;
    Day date;
    TimeSlot time;
    MyString AppointmentStatus;
    Patient* patient;

public:
    Appointment(const int&,const Day&,const TimeSlot&,Doctor*&, Patient*&,const MyString&);
    MyString GetAppointmentStatus() const;
    void SetAppointmentStatus(const MyString&);
    void CancelAppointment();
    Day GetDate();
    TimeSlot GetTime();
    friend ostream& operator<<(ostream&,const Appointment&); 
    int GetID() const;
    void DisplayAppointment() const;
    Doctor* GetDoctor();
    Patient* GetPatient();
    bool operator==(const Appointment* other) const;
    bool operator==(const Appointment& other) const;
    friend bool operator==(const int& other,const Appointment& o);
    bool operator==(const int& other) const;
    void RefundFee() const;
    bool CompareDID(Doctor* object);
    bool ComparePID(Patient* object);
    ~Appointment();
};

#endif 