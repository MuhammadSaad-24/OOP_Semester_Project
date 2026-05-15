#ifndef G_U_I_H
#define G_U_I_H

#include<SFML/Graphics.hpp>
#include"MyString.h"
#include<string>
#include"Patient.h"
#include"perscription.h"
#include"SecurityLog.h"

using namespace sf;
using namespace std;

class Hospital;
class SecurityLog;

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
    bool ShowBookAppointment(Patient* p,Storage<Doctor*>& doctors,Appointment*& app);
    void ShowAvailableSlotsofDay(Storage<TimeSlot*>*,float& y);
    void ShowCancelAppointment(Patient* p,Storage<Appointment*>& appointments);
    void ShowMyAppointments(Patient* p,Storage<Appointment*>& appointments);
    void ShowMyBills(class Patient* p,Storage<Bill*>& bills);
    void ShowPayBill(class Patient* p,Storage<Bill*>& bills);
    void ShowTopUp(class Patient* p);
    bool ShowPatientsPendingAppointments(Storage<Appointment*>& appointments);
    // doctor menus
    int ShowDoctorMenu(class Doctor* d);
    void ShowTodayAppointments(Doctor* d, Storage<Appointment*>& appointments);
    void ShowMarkComplete(Doctor* d, Storage<Appointment*>& appointments);
    void ShowMarkNoShow(class Doctor* d,Storage<Appointment*>& appointments);
    void ShowWritePrescription(Hospital* h,class Doctor* d,Storage<Appointment*>& appointments);
    void ShowDoctor(Doctor* d);
    bool ShowDoctorsBySpecialization(Storage<Doctor*>& doctors, const string& specialization);
    void ShowPatientMedicalHistory(Storage<Perscription*>& prescriptions,Storage<Patient*>& patients);

    // admin menus
    int ShowAdminMenu(class Admin* a);
    bool ShowAddDoctor(Storage<Doctor*>& doctors, Admin* a);
    bool ShowAddPatient(Storage<Patient*>& patients, Admin* a);
    bool ShowDischargePatient(Admin*,Storage<Patient*>&);    
    void ShowRemoveDoctor(Admin*,Storage<Doctor*>&);
    void ShowPatient (Patient*,float& y);
    void ShowDoctor (Doctor*, float& y);
    void ShowAppointment(Appointment*, float& y);
    void ShowBill(Bill*, float& y);
    void ShowAllPatient(Storage<Patient*>& patients);
    void ShowAllDoctor(Storage<Doctor*>& doctors);
    void ShowAllAppointments(Storage<Appointment*>& appointments);
    void ShowUnpaidBills(Storage<Bill*>& bills);
    void ShowSecurityLog(Storage<SecurityLog*>& );
    void ShowDailyReport(class Admin* a);
};

#endif