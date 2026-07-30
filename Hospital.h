#ifndef HOSPITAL_H
#define HOSPITAL_H

#include"Person.h"
#include"Patient.h"
#include"Doctor.h"
#include"Prescription.h"
#include"Template.h"
#include"Validator.h"
#include"InvalidInputException.h"
#include"HospitalException.h"
#include"SlotUnavailableException.h"
#include"InsufficientFundsException.h"
#include"MyString.h"
#include"appointment.h"
#include"GUI.h"
#include"admin.h"
#include"Filehandler.h"
#include"bill.h"
#include"SecurityLog.h"
#include"Date.h"
#include"Time.h"
#include<cstring>

class SFML_Linkage;
class SecurityLog;

class Hospital
{
private:
    static Hospital* Instance;
    Filehandler HospitalRecord;
    Storage<Doctor> Doctors;
    Storage<Patient> Patients;
    Storage<Appointment> Appointments;
    Storage<Bill> Bills;
    Storage<Prescription> Prescriptions;
    Storage<SecurityLog> SecurityBreach;
    Admin* admin;
    SFML_Linkage* Gui;
    static int count;
    Hospital(SFML_Linkage& G);
public:
    static Hospital* Construct(SFML_Linkage& G);
    static void Destroy();
    void LoadPatient();
    void LoadDoctor();
    void LoadAppointment(const int Aid,const int& Did,const int& Pid,Day&,TimeSlot&,const MyString status);
    void LoadPrescription(const int PersId,const int& Aid,const int& Did,const int& Pid,const Day&,const MyString medicines[],const int&,const MyString& notes);
    void LoadBills(const int Bid,const int& aid,const int& Pid,const float& amount,const char* status,Day&);
    void LoadSecurityLog(const int& id,TimeSlot&,Day&,const int& userID,const MyString& userType,const MyString& status);
    void Login();    
    void PatientMenu(Patient*);
    void DoctorMenu(Doctor*);
    void AdminMenu();
    void SortAppointmentsDescending();
    void SortPrescriptionsAsending();
    ~Hospital();
};
#endif