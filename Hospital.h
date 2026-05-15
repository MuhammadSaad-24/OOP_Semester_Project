#ifndef HOSPITAL_H
#define HOSPITAL_H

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
class Filehandler;

class Hospital
{
private:
    Storage<Doctor*> Doctors;
    Storage<Patient*> Patients;
    Storage<Appointment*> Appointments;
    Storage<Bill*> Bills;
    Storage<Perscription*> Perscriptions;
    Storage<SecurityLog*> SecurityBreach;
    Admin* admin;
    SFML_Linkage* Gui;
public:
    Hospital(SFML_Linkage& G);
    void LoadAllFiles();
    void LoadPatient();
    void LoadDoctor();
    void LoadAppointment(const int& Did,const int& Pid,Day&,TimeSlot&,const string status,const int Aid);
    void LoadPerscription(const int PersId,const int& Aid,const int& Did,const int& Pid,const Day&,const MyString medicines[],const MyString& notes);
    void LoadBills(const int Bid,const int& aid,const int& Pid,const float& amount,const char* status,Day&);
    void LoadSecurityLog(const int& id,TimeSlot&,Day&,const int& userID,const MyString& userType,const MyString& status);
    void SaveAllFiles();
    void Login();    
    void DischargePatient(Patient*);
    void PatientMenu(Patient*);
    void DoctorMenu(Doctor*);
    void AdminMenu(Admin*);
    bool BookAppointment(const Patient*&);
    void SortAppointmentsAscending(Storage<Appointment*>&);
    void SortPerscriptionsDesending(Storage<Perscription*>&);
    ~Hospital();
    //Hospital* Construct();

};
#endif