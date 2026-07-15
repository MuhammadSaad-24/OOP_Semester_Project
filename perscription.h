#ifndef PERSCRIPTION
#define PERSCRIPTION

#include"Date.h"
#include"Template.h"
#include"Doctor.h"
#include"Patient.h"
#include<cstring>
//#include"Patient.h"

class Doctor;
class Patient;
class Appointment;

class Perscription
{
private:
    const int PerscriptionID;
    Patient* patient;
    Doctor* doctor;
    Appointment* appointment;
    Storage<MyString> Medicines;
    MyString Notes;
    Day Date; 
public:
    Perscription(const int&,Patient*,Doctor*,Appointment*,const Day&,const MyString[],const int&,const MyString&);
    int GetID() const;
    Doctor* GetDoctor();
    Patient* GetPatient();
    Day GetDate() const;
    MyString GetNotes() const;
    int GetNumberofMedicines() const;
    MyString GetMedicineByIndex(const int& index);
    MyString GetMedicines() const;
    Appointment* GetAppointment();
    friend ostream& operator<<(ostream&,const Perscription&);
    bool CompareDID(Doctor* object);
    bool ComparePID(Patient* object);
    bool operator==(const Perscription* other) const;
    ~Perscription();
};

#endif