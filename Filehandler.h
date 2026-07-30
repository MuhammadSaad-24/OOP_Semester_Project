#ifndef FILEHANDLER
#define FILEHANDLER

#include"Doctor.h"
#include"bill.h"
#include"Prescription.h"
#include"Person.h"
#include"Patient.h"
#include"admin.h"
#include"Template.h"
#include"HospitalException.h"
#include"FileNotFound.h"
#include"SecurityLog.h"
#include"Date.h"
#include"Time.h"

#include<cstring>
#include<fstream>

using namespace std;

class SecurityLog;
class Hospial;

class Filehandler
{
private:

    fstream file;
    void GetWord(const char* line,char ExtractedWord[],int& start);
    void GetSentence(const char* line,char Extractedline[],int& start);
    int GetInteger(const char* line,int& start);
    float GetFloat(const char* line,int& start);
    Day GetDay(const char* line,int& start);
    TimeSlot GetTime(const char* line,int& start);

public:
    void SaveDoctorsRecord(Storage<Doctor>&);
    void LoadDoctorRecord(Storage<Doctor>&);
    void SavePatientRecord(Storage<Patient>&);
    void LoadPatientRecord(Storage<Patient>&);    
    void SaveAdminRecord(Admin*&);
    void LoadAdminRecord(Admin*&);
    void SavePrescriptions(Storage<Prescription>&);
    void LoadPrescriptions(Hospital*);
    void SaveAppointments(Storage<Appointment>&);
    void LoadAppointments(Hospital*);
    void SaveBills(Storage<Bill>&);
    void LoadBills(Hospital*);
    void SaveSecurityLog(Storage<SecurityLog>&);
    void LoadSecurityLog(Hospital*);
    void SaveDischargedRecord(Patient*);
};

#endif