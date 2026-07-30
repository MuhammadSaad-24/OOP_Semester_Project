#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include"Date.h"
#include"Template.h"
#include"Doctor.h"
#include"Patient.h"
#include<cstring>
//#include"Patient.h"

class Doctor;
class Patient;
class Appointment;

class Prescription
{
private:
    const int PrescriptionID;
    Patient* patient;
    Doctor* doctor;
    Appointment* appointment;
    Storage<MyString> Medicines;
    MyString Notes;
    Day Date; 
public:
    Prescription(const int&,Patient*,Doctor*,Appointment*,const Day&,const MyString[],const int&,const MyString&);
    int GetID() const;
    Doctor* GetDoctor();
    Patient* GetPatient();
    Day GetDate() const;
    MyString GetNotes() const;
    int GetNumberofMedicines() const;
    MyString GetMedicineByIndex(const int& index);
    MyString GetMedicines() const;
    Appointment* GetAppointment();
    friend ostream& operator<<(ostream&,const Prescription&);
    bool CompareDID(Doctor* object);
    bool ComparePID(Patient* object);
    bool operator==(const Prescription& other) const;
    bool operator==(const int&) const;
    friend bool operator==(const int&,const Prescription& );
    bool operator==(const Prescription* other) const;
    ~Prescription();
};

#endif