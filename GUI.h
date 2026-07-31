#ifndef G_U_I_H
#define G_U_I_H

#include<SFML/Graphics.hpp>
#include"MyString.h"
#include<string>
#include"Patient.h"
#include"Prescription.h"
#include"SecurityLog.h"
#include"FileNotFound.h"
#include"admin.h"

using namespace sf;
using namespace std;

class Hospital;
class SecurityLog;
class Admin;

class SFML_Linkage
{
private:
    static SFML_Linkage* instance;

    RenderWindow window;
    Font font;

    // theme colors
    Color bgColor;
    Color panelColor;
    Color buttonColor;
    Color buttonHover;
    Color accentColor;
    Color textColor;
    Color subTextColor;
    Color errorColor;
    Color successColor;
    Color warningColor;

    // private constructor — singleton
    SFML_Linkage();

    // internal helpers
    void DrawRect(float x, float y, float w, float h, Color col, float outline = 0, Color outlineCol = Color::White);
    bool IsMouseOver(float x, float y, float w, float h);
    void DrawCenteredText(const string& str, float y, int size, Color col);

public:
    // singleton
    static SFML_Linkage* GetInstance();
    static void Destroy();

    // window
    bool IsOpen();
    void Close();

    // basic drawing
    void Clear();
    void Display();
    void DrawText(const string& str, float x, float y, int size, Color col);
    void DrawButton(const string& label, float x, float y, float w, float h, Color col);
    void DrawHeader(const string& title, const string& subtitle = "");
    void DrawDivider(float y);
    void DrawStatusBadge(const string& status, float x, float y);
    void DrawInfoBox(const string& label, const string& value, float x, float y);
    // GetColors
    Color GetAccentColor();
    // input
    string GetTextInput(const string& prompt, float x, float y, bool isPassword = false);
    int    GetIntInput(const string& prompt, float x, float y);
    float  GetFloatInput(const string& prompt, float x, float y);

    // menus
    int ShowMenu(const string& title, const string options[], int count, const string& subtitle = "");
    int ShowLoginScreen();
    bool ShowLogin(const string& role, int& outID, string& outPassword);

    // messages
    void ShowSuccess(const string& msg);
    void ShowError(const string& msg);
    bool ShowConfirm(const string& msg);
    // patient menus
    int ShowPatientMenu(Patient* p);
    void ShowPatientInfoBar(Patient* p);
    Day ShowGettingDay();
    int ShowBookAppointment(Storage<Doctor>&,Patient* p,TimeSlot& time,Day& date);
    TimeSlot ShowAvailableSlotsofDay(Storage<TimeSlot>* availableSlots, const MyString& doctorName, Day& date);
    int ShowCancelAppointment(Patient* p);
    void ShowMyAppointments(Patient* p);
    void ShowMyBills( Patient* p);
    bool ShowPayBill( Patient* p);
    void ShowMyMedicalHistory(Patient* p);
    void ShowTopUp(Patient* p);
    bool ShowPatientsPendingAppointments(Storage<Appointment>*);
    // doctor menus
    int ShowDoctorMenu( Doctor* d);
    void ShowDoctorInfoBar(Doctor* d);
    void ShowTodayAppointments(Doctor* d);
    bool ShowMarkComplete(Doctor* d);
    bool ShowMarkNoShow(Doctor* d);
    bool ShowWritePrescription(Admin* admin, Doctor* d);
    void ShowDoctor(Doctor* d);
    bool ShowDoctorsBySpecialization(Storage<Doctor>& doctors, const MyString& specialization,float& y);
    void ShowPatientMedicalHistory(Doctor* d,Storage<Patient>& patients);
    void ShowDoctorSummaryBox(Doctor*);
    // admin menus
    int ShowAdminMenu( Admin* a);
    bool ShowAddDoctor(Storage<Doctor>& doctors, Admin* a);
    bool ShowAddPatient(Storage<Patient>& patients, Admin* a);
    int ShowDischargePatient(Storage<Patient>&);    
    bool ShowRemoveDoctor(Admin*,Storage<Doctor>&);
    void ShowPatient (Patient*,float& y);
    void ShowDoctor (Doctor*, float& y);
    void ShowAppointment(Appointment*, float& y);
    void ShowBill(Bill*, float& y);
    void ShowAllPatient(Storage<Patient>& patients);
    void ShowAllDoctor(Storage<Doctor>& doctors);
    void ShowAllAppointments(Storage<Appointment>& appointments);
    bool ShowUnpaidBills(Storage<Bill>& bills);
    void ShowSecurityLog(Storage<SecurityLog>& );
    void ShowDailyReport(class Admin* a);
};

#endif