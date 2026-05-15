#include"GUI.h"
#include"Patient.h"
#include"Doctor.h"
#include"admin.h"
#include<iostream>
#include<cstdlib>
#include<fstream>
using namespace std;
using namespace sf;

// ─────────────────────────────────────────────
//  SINGLETON
// ─────────────────────────────────────────────

SFML_Linkage* SFML_Linkage::instance = nullptr;

SFML_Linkage* SFML_Linkage::GetInstance()
{
    if (instance == nullptr)
        instance = new SFML_Linkage();
    return instance;
}

void SFML_Linkage::Destroy()
{
    if (instance != nullptr)
    {
        delete instance;
        instance = nullptr;
    }
}

// ─────────────────────────────────────────────
//  CONSTRUCTOR
// ─────────────────────────────────────────────

SFML_Linkage::SFML_Linkage() : window(VideoMode(1200, 800), "MediCore Hospital Management System")
{
    window.setFramerateLimit(60);

    bgColor      = Color(10,  18,  35);
    panelColor   = Color(20,  32,  55);
    buttonColor  = Color(0,   100, 180);
    buttonHover  = Color(0,   140, 230);
    accentColor  = Color(0,   200, 180);
    textColor    = Color(220, 230, 255);
    subTextColor = Color(120, 140, 180);
    errorColor   = Color(220, 50,  50);
    successColor = Color(0,   200, 120);
    warningColor = Color(220, 160, 0);

    if (!font.loadFromFile("DejaVuSans.ttf"))
        cout << "Font not found!" << endl;
}

// ─────────────────────────────────────────────
//  WINDOW
// ─────────────────────────────────────────────

bool SFML_Linkage::IsOpen()  { return window.isOpen(); }
void SFML_Linkage::Close()   { window.close(); }
void SFML_Linkage::Clear()   { window.clear(bgColor); }
void SFML_Linkage::Display() { window.display(); }

// ─────────────────────────────────────────────
//  INTERNAL HELPERS
// ─────────────────────────────────────────────

void SFML_Linkage::DrawRect(float x, float y, float w, float h, Color col, float outline, Color outlineCol)
{
    RectangleShape rect({w, h});
    rect.setPosition(x, y);
    rect.setFillColor(col);
    if (outline > 0)
    {
        rect.setOutlineThickness(outline);
        rect.setOutlineColor(outlineCol);
    }
    window.draw(rect);
}

bool SFML_Linkage::IsMouseOver(float x, float y, float w, float h)
{
    Vector2i mouse = Mouse::getPosition(window);
    return mouse.x >= x && mouse.x <= x + w &&
           mouse.y >= y && mouse.y <= y + h;
}

void SFML_Linkage::DrawCenteredText(const string& str, float y, int size, Color col)
{
    Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(col);
    float x = (1200.f - text.getLocalBounds().width) / 2.f;
    text.setPosition(x, y);
    window.draw(text);
}

// ─────────────────────────────────────────────
//  BASIC DRAWING
// ─────────────────────────────────────────────

void SFML_Linkage::DrawText(const string& str, float x, float y, int size, Color col)
{
    Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(col);
    text.setPosition(x, y);
    window.draw(text);
}

void SFML_Linkage::DrawButton(const string& label, float x, float y, float w, float h, Color col)
{
    DrawRect(x + 3, y + 3, w, h, Color(0, 0, 0, 60));
    DrawRect(x, y, w, h, col, 1, Color(255, 255, 255, 40));

    Text text;
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(19);
    text.setFillColor(Color::White);
    float tx = x + (w - text.getLocalBounds().width)  / 2.f;
    float ty = y + (h - text.getLocalBounds().height) / 2.f - 3.f;
    text.setPosition(tx, ty);
    window.draw(text);
}

void SFML_Linkage::DrawHeader(const string& title, const string& subtitle)
{
    DrawRect(0, 0, 1200, 70, panelColor);
    DrawRect(0, 68, 1200, 2, accentColor);
    DrawText("MediCore", 30, 18, 26, accentColor);
    DrawCenteredText(title, 18, 26, textColor);
    if (!subtitle.empty())
        DrawCenteredText(subtitle, 78, 17, subTextColor);
}

void SFML_Linkage::DrawDivider(float y)
{
    DrawRect(50, y, 1100, 1, Color(255, 255, 255, 25));
}

void SFML_Linkage::DrawStatusBadge(const string& status, float x, float y)
{
    Color col = subTextColor;
    if (status == "Pending"   || status == "pending")   col = warningColor;
    if (status == "Completed" || status == "completed") col = successColor;
    if (status == "Cancelled" || status == "cancelled") col = errorColor;
    if (status == "No-Show"   || status == "no-show")   col = Color(180, 80, 0);
    if (status == "paid")                               col = successColor;
    if (status == "unpaid")                             col = errorColor;

    DrawRect(x, y, 110, 26, Color(col.r, col.g, col.b, 40), 1, col);
    DrawText(status, x + 8, y + 5, 14, col);
}

void SFML_Linkage::DrawInfoBox(const string& label, const string& value, float x, float y)
{
    DrawRect(x, y, 340, 60, panelColor, 1, Color(255,255,255,20));
    DrawText(label, x + 12, y + 8,  14, subTextColor);
    DrawText(value, x + 12, y + 30, 20, textColor);
}

// ─────────────────────────────────────────────
//  INPUT
// ─────────────────────────────────────────────

string SFML_Linkage::GetTextInput(const string& prompt, float x, float y, bool isPassword)
{
    string input = "";
    bool done = false;

    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::TextEntered)
            {
                if      (event.text.unicode == 8  && !input.empty()) input.pop_back();
                else if (event.text.unicode == 13) done = true;
                else if (event.text.unicode == 27) return "";
                else if (event.text.unicode < 128) input += static_cast<char>(event.text.unicode);
            }
        }

        DrawText(prompt, x, y, 20, accentColor);
        DrawRect(x, y + 32, 500, 40, Color(30, 45, 70), 2, accentColor);
        string display = isPassword ? string(input.size(), '*') + "|" : input + "|";
        DrawText(display, x + 10, y + 40, 20, textColor);
        DrawText("Enter = confirm     Esc = cancel", x, y + 82, 14, subTextColor);

        window.display();
    }
    return input;
}

int SFML_Linkage::GetIntInput(const string& prompt, float x, float y)
{
    string input = "";
    bool done = false;

    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::TextEntered)
            {
                if      (event.text.unicode == 8  && !input.empty()) input.pop_back();
                else if (event.text.unicode == 13 && !input.empty()) done = true;
                else if (event.text.unicode >= 48 && event.text.unicode <= 57)
                    input += static_cast<char>(event.text.unicode);
            }
        }

        DrawText(prompt, x, y, 20, accentColor);
        DrawRect(x, y + 32, 300, 40, Color(30, 45, 70), 2, accentColor);
        DrawText(input + "|", x + 10, y + 40, 20, textColor);
        DrawText("Numbers only.  Enter = confirm", x, y + 82, 14, subTextColor);

        window.display();
    }
    return atoi(input.c_str());
}

float SFML_Linkage::GetFloatInput(const string& prompt, float x, float y)
{
    string input = "";
    bool done    = false;
    bool dotUsed = false;

    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::TextEntered)
            {
                if (event.text.unicode == 8 && !input.empty())
                {
                    if (input.back() == '.') dotUsed = false;
                    input.pop_back();
                }
                else if (event.text.unicode == 13 && !input.empty()) done = true;
                else if (event.text.unicode == 46 && !dotUsed) { input += '.'; dotUsed = true; }
                else if (event.text.unicode >= 48 && event.text.unicode <= 57)
                    input += static_cast<char>(event.text.unicode);
            }
        }

        DrawText(prompt, x, y, 20, accentColor);
        DrawRect(x, y + 32, 300, 40, Color(30, 45, 70), 2, accentColor);
        DrawText(input + "|", x + 10, y + 40, 20, textColor);
        DrawText("Enter amount.  Enter = confirm", x, y + 82, 14, subTextColor);

        window.display();
    }
    return atof(input.c_str());
}

// ─────────────────────────────────────────────
//  MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowMenu(const string& title, const string options[], int count, const string& subtitle)
{
    int   choice   = 0;
    bool  selected = false;

    float btnW  = 520;
    float btnH  = 52;
    float btnX  = (1200.f - btnW) / 2.f;
    float gap   = 10;
    float startY = subtitle.empty() ? 110 : 140;

    while (window.isOpen() && !selected)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            // mouse click
            if (event.type == Event::MouseButtonPressed)
            {
                for (int i = 0; i < count; i++)
                {
                    float btnY = startY + i * (btnH + gap);
                    if (IsMouseOver(btnX, btnY, btnW, btnH))
                    {
                        choice   = i + 1;
                        selected = true;
                    }
                }
            }

            // keyboard 1-9
            if (event.type == Event::TextEntered)
            {
                if (event.text.unicode >= 49 && event.text.unicode <= 57)
                {
                    int num = event.text.unicode - 48;
                    if (num <= count) { choice = num; selected = true; }
                }
            }
        }

        window.clear(bgColor);
        DrawHeader(title, subtitle);

        for (int i = 0; i < count; i++)
        {
            float btnY = startY + i * (btnH + gap);
            Color col;

            // last option = logout/exit in red
            if (i == count - 1)
                col = IsMouseOver(btnX, btnY, btnW, btnH) ? Color(220, 60, 60) : Color(150, 35, 35);
            else
                col = IsMouseOver(btnX, btnY, btnW, btnH) ? buttonHover : buttonColor;

            DrawButton(to_string(i + 1) + ".  " + options[i], btnX, btnY, btnW, btnH, col);
        }

        DrawCenteredText("Press number key or click to select", startY + count * (btnH + gap) + 12, 15, subTextColor);
        window.display();
    }
    return choice;
}

// ─────────────────────────────────────────────
//  LOGIN SCREEN
// ─────────────────────────────────────────────

int SFML_Linkage::ShowLoginScreen()
{
    string options[] = {"Patient", "Doctor", "Admin", "Exit"};
    return ShowMenu("Welcome to MediCore", options, 4, "Hospital Management System");
}

bool SFML_Linkage::ShowLogin(const string& role, int& outID, string& outPassword)
{
    bool cancelled = false;
    int  count     = 0;

    // get ID
    window.clear(bgColor);
    DrawHeader(role + " Login", "Enter your credentials");
    DrawRect(350, 130, 500, 80, panelColor, 1, accentColor);
    DrawText("Role: " + role, 370, 148, 18, accentColor);
    DrawText("Enter ID and Password to continue", 370, 172, 15, subTextColor);
    window.display();

    outID = GetIntInput("Enter " + role + " ID:", 350, 280);

    if (outID == 0)
        return false;

    // get password with validation
    do
    {
        window.clear(bgColor);
        DrawHeader(role + " Login", "Enter your credentials");
        DrawText("ID: " + to_string(outID), 350, 240, 20, accentColor);
        window.display();

        outPassword = GetTextInput("Enter Password:", 350, 300, true);

        if (outPassword.empty())
            return false;

        try
        {
            if (!Validator::ValidatePassword(outPassword))
                throw Invalidinput("Invalid password. Minimum 6 characters required.");
            else
                break;  // password valid — exit loop
        }
        catch (const Hospitalexception& e)
        {
            ShowError(e.what());
            count++;
        }

    } while (count < 3);

    if (count >= 3)
    {
        ShowError("Too many failed attempts.");
        return false;
    }

    return true;
}
// ─────────────────────────────────────────────
//  MESSAGES
// ─────────────────────────────────────────────

void SFML_Linkage::ShowSuccess(const string& msg)
{
    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)         window.close();
            if (event.type == Event::KeyPressed)     done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
        window.clear(bgColor);
        DrawHeader("Success");
        DrawRect(200, 260, 800, 130, panelColor, 2, successColor);
        DrawCenteredText(msg, 300, 22, successColor);
        DrawCenteredText("Press any key or click to continue", 410, 15, subTextColor);
        window.display();
    }
}

void SFML_Linkage::ShowError(const string& msg)
{
    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
        window.clear(bgColor);
        DrawHeader("Error");
        DrawRect(200, 260, 800, 130, panelColor, 2, errorColor);
        DrawCenteredText(msg, 300, 22, errorColor);
        DrawCenteredText("Press any key or click to continue", 410, 15, subTextColor);
        window.display();
    }
}

bool SFML_Linkage::ShowConfirm(const string& msg)
{
    bool result = false;
    bool done   = false;

    float btnY = 380;
    float yesX = 330, noX = 670;
    float btnW = 180, btnH = 50;

    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(yesX, btnY, btnW, btnH)) { result = true;  done = true; }
                if (IsMouseOver(noX,  btnY, btnW, btnH)) { result = false; done = true; }
            }
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Y)      { result = true;  done = true; }
                if (event.key.code == Keyboard::N)      { result = false; done = true; }
                if (event.key.code == Keyboard::Escape) { result = false; done = true; }
            }
        }

        window.clear(bgColor);
        DrawHeader("Confirm Action");
        DrawRect(200, 230, 800, 120, panelColor, 1, accentColor);
        DrawCenteredText(msg, 275, 22, textColor);

        Color yesCol = IsMouseOver(yesX, btnY, btnW, btnH) ? successColor       : Color(0, 140, 80);
        Color noCol  = IsMouseOver(noX,  btnY, btnW, btnH) ? Color(220, 60, 60) : Color(150, 35, 35);

        DrawButton("Y  Yes", yesX, btnY, btnW, btnH, yesCol);
        DrawButton("N  No",  noX,  btnY, btnW, btnH, noCol);
        DrawCenteredText("Press Y or N", 450, 15, subTextColor);

        window.display();
    }
    return result;
}

// ─────────────────────────────────────────────
//  PATIENT MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowPatientMenu(Patient* p)
{
    string options[] = {
        "Book Appointment",
        "Cancel Appointment",
        "View My Appointments",
        "View My Medical Records",
        "View My Bills",
        "Pay Bill",
        "Top Up Balance",
        "Logout"
    };

    int choice = 0;
    bool running = true;
    while (running && window.isOpen())
    {
        window.clear(bgColor);

        // show balance info bar at top right
        DrawHeader("Patient Menu", "Welcome, " + p->GetName());
        DrawRect(900, 78, 280, 30, Color(0, 80, 50), 1, successColor);
        DrawText("Balance: PKR " + to_string((int)p->GetBalance()), 910, 83, 15, successColor);

        choice = ShowMenu("Patient Menu", options, 8, "Welcome, " + p->GetName());
        running = false;
    }
    return choice; 
}
void SFML_Linkage::ShowAvailableSlotsofDay(Storage<TimeSlot*>* AvailableSlots,float& y)
{
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Hour : ", 100, y + 50, 18, accentColor);
    DrawText("Minutes : ", 300, y + 50, 18, accentColor);
    y += 35;

    int found = 0;
    for (int i = 0; i < AvailableSlots->GetSize(); i++)
    {
        Color rowCol = (found % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
        DrawRect(50, y, 1100, 28, rowCol);

        DrawText(to_string((*AvailableSlots)[i]->GetHours()), 100, y + 50, 18, accentColor);
        DrawText(to_string((*AvailableSlots)[i]->GetMinutes()), 300, y + 50, 18, accentColor);
        found++;
        y += 32;
    }
    
}
bool SFML_Linkage::ShowBookAppointment(Patient* patient,Storage<Doctor*>& doctors,Appointment*& app)
{
    window.clear(bgColor);
    DrawHeader("Book Appointment");

    string spec = GetTextInput("Enter Doctor's Specialization:", 100, 120);
    
    int Did,Dindex = 0,count = 0;
    MyString specialization;
    specialization = spec;
    bool flag = 0;

    if (spec.empty()) return 0;

    flag = ShowDoctorsBySpecialization(doctors, specialization);
    
    if(!flag)
    {
        cout << "No Doctor with Such Specialization : ";
        return 0;
    }
    else
    {

        do 
        {
            window.clear(bgColor);
            DrawHeader("Book Appointment");
            DrawText("Enter Doctor ID to book appointment : ", 100, 120, 20, accentColor);
            Did = GetIntInput("Enter Doctor ID", 100, 160);
    
            Dindex = 0;
            try
            {
                if(!Validator::ValidateIDinData(Did,doctors))
                {
                    throw Invalidinput("Invalid Input Doctor ID does not Exist ");
                }
                else
                {
                    flag = 1;
                    Dindex = doctors.GetIndex(Did);
                }
            }
            catch(Hospitalexception& a)
            {
                ShowError("Invalid Input Doctor ID does not Exist ");
                flag = 0;
            }

            count++;  
        }while( count <= 3 && !flag);
        
        if (count >= 3)
        {
            ShowError("Too many failed attempts. Returning to menu.");
            return 0;
        }
        
        int hour,min,dat,mon,year,flag = 1;
        count = 0;

        Doctor* doctor = doctors[Dindex];

        do
        {
            window.clear(bgColor);
            DrawHeader("Book Appointment with Dr. " + doctors[Dindex]->GetName());
            DrawText("Enter Date of Appointment : ", 100, 120, 20, accentColor);
            DrawText("Date : ", 100, 160, 18, accentColor);
            dat = GetIntInput("DD", 160, 160);
            DrawText("Month : ", 300, 160, 18, accentColor);
            mon = GetIntInput("MM", 380, 160);
            DrawText("Year : ", 500, 160, 18, accentColor); 
            year = GetIntInput("YYYY", 580, 160);

            try
            {
               if(!Validator::ValidateDate(dat,mon,year))
                {
                    throw Invalidinput("Invalid Date! Use Format : DD-MM-YYYY ");
                    flag = 0; 
                }
                else
                    flag = 1;   
            }
            catch(Hospitalexception& e)
            {
                ShowError(e.what());
            }
        
            count++;
        
        }while(count < 3 && !flag);
        
        if (count >= 3 && !flag)
        {
            ShowError("Too many failed attempts. Returning to menu.");
            return 0;
        }

        Day date(dat,mon,year);  
        TimeSlot time;
        Storage<TimeSlot*>* availableSlots = doctor->GetAvailableSlotsofDay(date);
                    
        count = 0;
        do
        {
            float y = 90;
            window.clear(bgColor);
            DrawHeader("Book Appointment with Dr. " + doctors[Dindex]->GetName(),"Choose from Available Slots");
            ShowAvailableSlotsofDay(availableSlots,y);

            DrawText("Enter Time for Appointment : ", 100, y + 100, 20, accentColor);

            DrawText("Hour : ", 100,y + 160, 18, accentColor);
            hour = GetIntInput("", 160,y + 160);
            DrawText("Minutes : ", 300, y + 160, 18, accentColor);
            min = GetIntInput("", 380, y + 160);
        
            try
            {
                if(!Validator::ValidateTime(hour,min))
                {   
                    throw Invalidinput("Invalid Time! Use Format : HH:MM ");
                    flag = 0; 
                }

                time.SetTimeSlot(hour,min);

                if (doctor->IsSlotBooked(time,date))
                    throw SlotUnavailable(time,date);
            
                else
                    flag = 1;   
    
            }
            catch(Hospitalexception& e)
            {
                ShowError(e.what());
            }
        
            count++;
            
        }while(count < 3 && !flag);

        for(int i = 0;i < availableSlots->GetSize();i++)
        {
            delete (*availableSlots)[i];
            (*availableSlots)[i] = nullptr;
        }
        
        delete availableSlots;
        availableSlots = nullptr;
        if (count >= 3 && !flag)
        {
            ShowError("Too many failed attempts. Returning to menu.");
            return 0;
        }


        try
        {
            if(patient->GetBalance() < doctor->GetFee())
                throw Insufficientfunds(patient->GetBalance(), doctor->GetFee());

            else
            {
                app = new Appointment(Storage<Appointment*>::GetCount(), date, time, doctors[Dindex],patient);
                doctor->AddAppointment(app);
                patient->Bookappointment(app);
                ShowSuccess("Appointment ID : " + to_string(Storage<Appointment*>::GetCount()) + " with Dr. " + doctor->GetName() + " on " + date.GetString() + " at " + time.GetString() + "is Fixed");
                Storage<Appointment*>::IncreaseCount();
                
                return 1;
            }
            
        }
        catch(Hospitalexception& a)
        {
            ShowError(a.what());
            cout << a.what() << endl;
            return 0;
        }
        
    }

    // validation and booking logic is called from Patient/Admin
    // GUI just collects input and displays results
}

void SFML_Linkage::ShowCancelAppointment(Patient* p,Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("Cancel Appointment");

    // display pending appointments
    bool hasPending = ShowPatientsPendingAppointments(appointments);

    if (!hasPending)
    {
        ShowError("You have no pending appointments.");
        return;
    }

    int id = GetIntInput("Enter Appointment ID to cancel:", 100, 400);
    if (id == 0) return;

    int Aindex = appointments.GetIndex(id);

    try
    {
        if(Aindex == -1)
        {
            throw Invalidinput("Invalid Appointment ID ");
        }
        if(!(appointments[Aindex]->GetPatient() == p))
            throw Invalidinput("Appointment Does Not Belong To You");

        if(!Validator::ValidateToLowerString("pending",appointments[Aindex]->GetAppointmentStatus().GetString()))
            throw Invalidinput("Appointment is Not Pending");
    }
    catch(Hospitalexception& e)
    {
        ShowError(e.what());
        return;
    }
    
    
    if (ShowConfirm("Cancel appointment ID: " + to_string(id) + "?"))
    {
        bool result = p->CancelAppointment(id);
        ShowSuccess("Appointment cancelled successfully. Fee refunded.");
    }
}

void SFML_Linkage::ShowMyAppointments(Patient* p,Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("My Appointments");

    // display header row
    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("ID", 60, y + 6, 16, accentColor);
    DrawText("Doctor", 150, y + 6, 16, accentColor);
    DrawText("Date", 400, y + 6, 16, accentColor);
    DrawText("Time", 580, y + 6, 16, accentColor);
    DrawText("Status", 720, y + 6, 16, accentColor);
    y += 40;

    for (int i = 0; i < appointments.GetSize(); i++)
    {
        if (appointments[i]->GetPatient() == p)
        {
            DrawRect(50, y, 1100, 28, Color(255,255,255,5));
            DrawText(to_string(appointments[i]->GetID()), 60, y + 4, 16, textColor);
            DrawText(to_string(appointments[i]->GetDoctor()->GetID()), 200, y + 4, 16, textColor);
            DrawText(to_string(appointments[i]->GetDoctor()->GetFee()), 450, y + 4, 16, textColor);
            DrawText(appointments[i]->GetDate().GetString(), 680, y + 4, 16, textColor);
            DrawText(appointments[i]->GetTime().GetString(), 720, y + 4, 16, textColor);
            DrawText(appointments[i]->GetAppointmentStatus().GetString(), 800, y + 4, 16, textColor);

            y += 32;
        }
    }

    DrawText("Press any key to go back", 60, y + 40, 16, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}

void SFML_Linkage::ShowMyBills(Patient* p,Storage<Bill*>& bills)
{
    window.clear(bgColor);
    DrawHeader("My Bills");

    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Bill ID", 60, y + 6, 16, accentColor);
    DrawText("Appointment ID", 200, y + 6, 16, accentColor);
    DrawText("Amount (PKR)", 450, y + 6, 16, accentColor);
    DrawText("Status", 680, y + 6, 16, accentColor);
    DrawText("Date", 850, y + 6, 16, accentColor);
    y += 40;

    for (int i = 0; i < bills.GetSize(); i++)
    {
        if (bills[i]->GetPatient() == p)
        {
            DrawRect(50, y, 1100, 28, Color(255,255,255,5));
            DrawText(to_string(bills[i]->GetID()), 60, y + 4, 16, textColor);
            DrawText(to_string(bills[i]->GetAppointment()->GetID()), 200, y + 4, 16, textColor);
            DrawText("PKR " + to_string(bills[i]->GetAmount()), 450, y + 4, 16, textColor);
            DrawText(bills[i]->GetPaymentStatus().GetString(), 680, y + 4, 16, textColor);
            DrawText(bills[i]->GetDate().GetString(), 850, y + 4, 16, textColor);

            y += 32;
        }
    }
    
    DrawText("Press any key to go back", 60, y + 40, 16, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}

void SFML_Linkage::ShowPayBill(Patient* p,Storage<Bill*>& bills)
{
    window.clear(bgColor);
    DrawHeader("Pay Bill");
    
    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Bill ID", 60, y + 6, 16, accentColor);
    DrawText("Appointment ID", 200, y + 6, 16, accentColor);
    DrawText("Amount (PKR)", 450, y + 6, 16, accentColor);
    DrawText("Status", 680, y + 6, 16, accentColor);
    DrawText("Date", 850, y + 6, 16, accentColor);
    y += 40;

    bool billFound = false;
    for (int i = 0; i < bills.GetSize(); i++)
    {
        if (bills[i]->GetPatient() == p && Validator::ValidateToLowerString("unpaid",bills[i]->GetPaymentStatus().GetString()))
        {
            DrawText(to_string(bills[i]->GetID()), 50, y + 4, 16, textColor);
            DrawText(to_string(bills[i]->GetAppointment()->GetID()), 200, y + 4, 16, textColor);
            DrawText("PKR " + to_string(bills[i]->GetAmount()), 450, y + 4, 16, textColor);
            DrawText(bills[i]->GetDate().GetString(), 550, y + 4, 16, textColor);
            
            y+= 35;
            billFound = true;
        }
    }
    
    if (!billFound)
    {
        ShowError("No unpaid Bill found.");
        return;
    }

    int billId = GetIntInput("Enter Bill ID to pay:", 100, 200);
    if (billId == 0) return;

    int bindex = bills.GetIndex(billId);
    
    if (ShowConfirm("Pay Bill ID: " + to_string(billId) + "?"))
    {
        p->PayBill(bills[bindex]);
        ShowSuccess("Bill paid successfully. (Connect to your PayBill logic)");
    }
}

void SFML_Linkage::ShowTopUp(Patient* p)
{
    window.clear(bgColor);
    DrawHeader("Top Up Balance");

    DrawInfoBox("Current Balance", "PKR " + to_string((int)p->GetBalance()), 430, 150);

    float amount = GetFloatInput("Enter amount to add (PKR):", 100, 280);
    
    if (!Validator::ValidatePositiveNumber(amount))
    {
        ShowError("Amount must be greater than 0.");
        return;
    }

    if (ShowConfirm("Add PKR " + to_string((int)amount) + " to your balance?"))
    {
        p->operator+=(amount);
        ShowSuccess("Balance updated. New balance: PKR " + to_string(p->GetBalance()));
    }
}

bool SFML_Linkage::ShowPatientsPendingAppointments(Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("Pending Appointments");

    // table header
    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("ID",      60,  y + 6, 15, accentColor);
    DrawText("Doctor Name",    130, y + 6, 15, accentColor);
    DrawText("Date", 500, y + 6, 15, accentColor);
    DrawText("TimeSlot",800, y + 6, 15, accentColor);
    y += 35;

    // find and display matching doctors
    int found = 0;
    for (int i = 0; i < appointments.GetSize() && y < 730; i++)
    {
        // case insensitive comparison using tolower
        if (Validator::ValidateToLowerString("pending",appointments[i]->GetAppointmentStatus().GetString()))
        {
            Color rowCol = (found % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
            DrawRect(50, y, 1100, 28, rowCol);

            DrawText(to_string(appointments[i]->GetID()),                                    60,  y + 4, 15, textColor);
            DrawText("Dr. " + appointments[i]->GetDoctor()->GetFirstName(),                  130, y + 4, 15, textColor);
            DrawText(appointments[i]->GetDate().GetString(),                                 500, y + 4, 15, textColor);
            DrawText(to_string((int)appointments[i]->GetDoctor()->GetFee()),                 800, y + 4, 15, textColor);

            DrawDivider(y + 28);
            y += 32;
            found++;
        }
    }

    // no doctors found
    if (found == 0)
        DrawText("No Appointment Found With Pending Status: ", 60, y, 18, errorColor);
    else
        DrawText(to_string(found) + " Appointment(s) found", 60, y + 10, 16, successColor);

    DrawText("Press any key to go back", 50, 760, 15, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }

    if(found > 0)
        return 1;
    else
        return 0;
}

// ─────────────────────────────────────────────
//  DOCTOR MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowDoctorMenu(Doctor* d)
{
    string options[] = {
        "View Today's Appointments",
        "Mark Appointment Complete",
        "Mark Appointment No-Show",
        "Write Prescription",
        "View Patient Medical History",
        "Logout"
    };

    bool running = true;
    while (running && window.isOpen())
    {
        int choice = ShowMenu("Doctor Menu",  options, 6,"Dr. " + d->GetName() + " | " + d->GetSpecialization());
    
        if(choice == 6)
            running = false;
        
        return choice;
    }

    return -1;
}

void SFML_Linkage::ShowTodayAppointments(Doctor* d,Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("Today's Appointments");

    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Appt ID", 60,  y + 6, 16, accentColor);
    DrawText("Patient Name", 200, y + 6, 16, accentColor);
    DrawText("Time Slot", 500, y + 6, 16, accentColor);
    DrawText("Status", 700, y + 6, 16, accentColor);
    y += 40;

    for (int i = 0; i < appointments.GetSize(); i++)
    {
        if (appointments[i]->GetDoctor() == d && appointments[i]->GetDate() == Day::GetTodayDate() && !Validator::ValidateToLowerString("pending",appointments[i]->GetAppointmentStatus().GetString()))
        {
            DrawRect(50, y, 1100, 28, Color(255,255,255,5));
            DrawText(to_string(appointments[i]->GetID()), 60, y + 4, 16, textColor);
            DrawText(appointments[i]->GetPatient()->GetName(), 200, y + 4, 16, textColor);
            DrawText(appointments[i]->GetTime().GetString(), 500, y + 4, 16, textColor);
            DrawText(appointments[i]->GetAppointmentStatus().GetString(), 700, y + 4, 16, textColor);

            y += 32;
        }
    }
    
    DrawText("Press any key to go back", 60, y + 40, 16, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}

void SFML_Linkage::ShowMarkComplete(Doctor* d,Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("Mark Appointment Complete");

    int id = GetIntInput("Enter Appointment ID:", 100, 200);

    int Aindex = appointments.GetIndex(id);
    try
    {
        if (!Validator::ValidatePositiveNumber(id))
        {
            throw Invalidinput("ID Should be Positive Number");
        }
        if(!Validator::ValidateIDinData(id,appointments))
            throw Invalidinput("Appointment Does Not Exist");
        
        if (appointments[Aindex]->GetDoctor() != d )
            throw("Appointment ID Does Not Belong to You");
    }
    catch(const Hospitalexception& e)
    {
        ShowError(e.what());
        return;
    }
    
    if (ShowConfirm("Mark Appointment " + to_string(id) + " as Completed?"))
    {
        appointments[Aindex]->SetAppointmentStatus("completed");
        ShowSuccess("Appointment marked as completed.");
    }
}

void SFML_Linkage::ShowMarkNoShow(Doctor* d,Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("Mark Appointment No-Show");

    int id = GetIntInput("Enter Appointment ID:", 100, 200);
    
    int Aindex = appointments.GetIndex(id);
    try
    {
        if (!Validator::ValidatePositiveNumber(id))
        {
            throw Invalidinput("ID Should be Positive Number");
        }
        if(!Validator::ValidateIDinData(id,appointments))
            throw Invalidinput("Appointment Does Not Exist");
        
        if (appointments[Aindex]->GetDoctor() != d )
            throw("Appointment ID Does Not Belong to You");
    }
    catch(const Hospitalexception& e)
    {
        ShowError(e.what());
        return;
    }
    
    if (ShowConfirm("Mark Appointment " + to_string(id) + " as No-Show?"))
    {
        appointments[Aindex]->SetAppointmentStatus("no-show");
        ShowSuccess("Appointment marked as no-show.");
    }
}

void SFML_Linkage::ShowWritePrescription(Hospital* h, Doctor* d, Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("Write Prescription");

    int appId = GetIntInput("Enter Appointment ID:", 100, 120);
    int Aindex = appointments.GetIndex(appId);

    try
    {
        if (!Validator::ValidatePositiveNumber(appId))
        {
            throw Invalidinput("ID Should be Positive Number");
        }
        if(!Validator::ValidateIDinData(appId,appointments))
            throw Invalidinput("Appointment Does Not Exist");
        
        if (appointments[Aindex]->GetDoctor() != d )
            throw("Appointment ID Does Not Belong to You");
    }
    catch(const Hospitalexception& e)
    {
        ShowError(e.what());
        return;
    }

    window.clear(bgColor);
    DrawHeader("Write Prescription", "Appointment ID: " + to_string(appId));

    MyString medicines[10];

    GetTextInput("Enter Medicines (e.g. Paracetamol 500mg;Amoxicillin 250mg):", 100, 200);
    float y = 110;
    bool flag = 0;
    for (int i = 0;i < 10 ; i++)
    {
        medicines[i] = GetTextInput("Medicine " + to_string(i+1) + " (leave blank to finish):", 100, 200 + i * 40);        
        
        DrawText("Press Escape to Exit or Any Key to Continue", 60,200 + i * 40 + y + 40, 16, subTextColor);

        window.display();
    
        bool done = false;
        while (window.isOpen() && !done)
        {
            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)             
                {
                    window.close();
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)         
                {
                    done = true;
                    flag = 1;
                }    
                if (event.type == Event::MouseButtonPressed) done = true;
            }
        }

        if(flag)
            break;
    }
    
    if (medicines[0].GetSize() == 0) return;
    
    window.clear(bgColor);
    DrawHeader("Write Prescription");

    MyString notes = GetTextInput("Enter Notes:", 100, 200);

    if (ShowConfirm("Save prescription for Appointment " + to_string(appId) + "?"))
    {
        h->LoadPerscription(Storage<Perscription*>::GetCount(),appId,d->GetID(),appointments[Aindex]->GetPatient()->GetID(),Day::GetTodayDate(), medicines, notes);
        // connect to your WritePrescription logic
        ShowSuccess("Prescription saved successfully.");
    }
}
void SFML_Linkage::ShowPatientMedicalHistory(Storage<Perscription*>& prescriptions, Storage<Patient*>& patients)
{
    window.clear(bgColor);
    DrawHeader("View Medical History");
    int id = GetIntInput("Enter Patient ID:", 100, 120);
    int Pindex = patients.GetIndex(id);

    bool flag = 0;
    try
    {
        if (!Validator::ValidatePositiveNumber(id))
        {
            throw Invalidinput("ID Should be Positive Number");
        }
        if(!Validator::ValidateIDinData(id,patients))
            throw Invalidinput("Appointment Does Not Exist");
        
        for (int i = 0; i < prescriptions.GetSize(); i++)
        {
            if(prescriptions[i]->GetPatient() == patients[Pindex] && !flag)
                flag = 1;
        }
        if(!flag)
            throw Invalidinput("No Previous Medical History");
    }
    catch(const Hospitalexception& e)
    {
        ShowError(e.what());
        return;
    }
    Patient* p = patients[Pindex];

    window.clear(bgColor);
    DrawHeader("Medical History", p->GetName());

    
    float y = 120;

    if (prescriptions.GetSize() == 0)
    {
        DrawRect(200, 300, 800, 80, panelColor, 1, subTextColor);
        DrawCenteredText("No medical records found.", 330, 22, subTextColor);
    }
    else
    {
        int i = 0;
        for (int i = 0; i < prescriptions.GetSize() && y < 720; i++)
        {
            if(prescriptions[i]->GetPatient() == p)
            {
                // prescription card
                DrawRect(50, y, 1100, 120, panelColor, 1, Color(255,255,255,20));

                // card header — date and doctor
            
                DrawRect(50, y, 1100, 30, Color(0, 80, 120));
                DrawText("Date: " + prescriptions[i]->GetDate().GetString(),                               60,  y + 6,  15, accentColor);
                DrawText("Dr. " + prescriptions[i]->GetDoctor()->GetName(), 400, y + 6, 15, textColor);
                DrawText("Appt ID: " + to_string(prescriptions[i]->GetAppointment()->GetID()),              850, y + 6,  15, subTextColor);

                // medicines
                DrawText("Medicines:",          60,  y + 38, 15, subTextColor);
                DrawText(string(prescriptions[i]->GetMedicines()), 160, y + 38, 16, textColor);

                // notes
                DrawText("Notes:",              60,  y + 68, 15, subTextColor);
                DrawText(string(prescriptions[i]->GetNotes()), 160, y + 68, 16, Color(200, 220, 180));

                DrawDivider(y + 120);
            y += 130;
            }
            
        }

        DrawText(to_string(i) + " doctor(s) found", 60, y + 10, 16, successColor);
        DrawText("Total Records: " + to_string(prescriptions.GetSize()), 60, y + 10, 16, successColor);
    }

    DrawText("Press any key to go back", 50, 760, 15, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}
void SFML_Linkage::ShowDoctor(Doctor* d)
{
    window.clear(bgColor);
    DrawHeader("Doctor Profile");

    DrawInfoBox("Name", "Dr. " + d->GetName(), 50, 120);
    DrawInfoBox("Specialization", d->GetSpecialization(), 50, 200);
    DrawInfoBox("Consultation Fee", "PKR " + to_string(d->GetFee()), 50, 280);

    //DrawText("(Connect to your doctor profile display logic)", 50, 360, 18, subTextColor);
    DrawText("Press any key to go back", 50, 400, 16, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}

bool SFML_Linkage::ShowDoctorsBySpecialization(Storage<Doctor*>& doctors, const string& specialization)
{
    window.clear(bgColor);
    DrawHeader("Doctors - " + specialization);

    // table header
    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("ID",      60,  y + 6, 15, accentColor);
    DrawText("Name",    130, y + 6, 15, accentColor);
    DrawText("Contact", 500, y + 6, 15, accentColor);
    DrawText("Fee(PKR)",800, y + 6, 15, accentColor);
    y += 35;

    // find and display matching doctors
    int found = 0;
    for (int i = 0; i < doctors.GetSize() && y < 730; i++)
    {
        MyString Specialization = specialization.c_str();
        // case insensitive comparison using tolower
        bool match = Validator::ValidateToLowerString(Specialization.GetString(),doctors[i]->GetSpecialization().GetString());

        if (match)
        {
            Color rowCol = (found % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
            DrawRect(50, y, 1100, 28, rowCol);

            DrawText(to_string(doctors[i]->GetID()),                                    60,  y + 4, 15, textColor);
            DrawText("Dr. " + doctors[i]->GetName(), 130, y + 4, 15, textColor);
            DrawText(doctors[i]->GetPhoneNo(),                                          500, y + 4, 15, textColor);
            DrawText(to_string((int)doctors[i]->GetFee()),                              800, y + 4, 15, textColor);

            DrawDivider(y + 28);
            y += 32;
            found++;
        }
    }

    // no doctors found
    if (found == 0)
        DrawText("No doctors found for specialization: " + specialization, 60, y, 18, errorColor);
    else
        DrawText(to_string(found) + " doctor(s) found", 60, y + 10, 16, successColor);

    DrawText("Press any key to go back", 50, 760, 15, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }

    if(found > 0)
        return 1;
    else
        return 0;
}
// ─────────────────────────────────────────────
//  ADMIN MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowAdminMenu(Admin* a)
{
    string options[] = 
    {
        "Add Doctor",
        "Remove Doctor",
        "View All Patients",
        "View All Doctors",
        "View All Appointments",
        "View Unpaid Bills",
        "Discharge Patient",
        "View Security Log",
        "Generate Daily Report",
        "Add Patient",
        "Logout"
    };

    bool running = true;
    int choice;
    while (running && window.isOpen())
    {
        window.clear(bgColor);

        DrawHeader("Patient Menu", "Welcome, " + a->GetName());
        DrawRect(900, 78, 280, 30, Color(0, 80, 50), 1, successColor);

        choice = ShowMenu("Admin Panel", options, 11, "MediCore Administration");
        running = false;  
    }

    return choice;
}

bool SFML_Linkage::ShowAddDoctor(Storage<Doctor*>& doctors, Admin* a)
{
    int count = 0;
    window.clear(bgColor);
    DrawHeader("Add Doctor");

    MyString fname  = GetTextInput("First Name:", 100, 110);
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString lname  = GetTextInput("Last Name:", 100, 110);
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString spec   = GetTextInput("Specialization:", 100, 110);
    
    MyString contact;
    do
    {
        window.clear(bgColor); DrawHeader("Add Doctor");
        contact = GetTextInput("Contact (11 digits):", 100, 110);
        bool flag = 0;
        try
        {
            if(!Validator::ValidateContact(contact))
                throw Invalidinput("Invaid Input! (11 Digits only,Avoid any Character)");
            else
                break;
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Doctor");
            ShowError(a.what());
            flag = 0;
            count++;
            continue;
        }
    
    }while(count <= 3);

    if(count >= 3) return 0;
    
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString Gender = GetTextInput("Enter Gender :", 100, 110);
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString Age = GetTextInput("Enter Age :", 100, 110);
    window.clear(bgColor); DrawHeader("Add Doctor");
    float  fee    = GetFloatInput("Consultation Fee (PKR):", 100, 110);
    
    count = 0;
    MyString pass;

    do
    {
        window.clear(bgColor); DrawHeader("Add Doctor");
        pass   = GetTextInput("Create Password (min 6 chars):", 100, 110);
        try
        {
            if(!Validator::ValidatePassword(pass))
                throw Invalidinput("Invaid Input! Minimum 6 characters and Avoid Spaces");
            else
                break;
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Doctor");
            ShowError(a.what());
            count++;
        }
    
    }while(count <= 3);

    if(count >= 3) return 0;
    
    if (ShowConfirm("Add Dr. " + fname + " " + lname + " (" + spec + ")?"))
    {
        ShowSuccess("Doctor ID : " + to_string(Storage<Doctor*>::GetCount()) + " Added Successfully");
        //doc = new Doctor(id,);
        a->AddDoctors(doctors,fname,lname,stoi(Age),Gender,contact,pass,spec,fee);
        return 1;
    }

    return 0;
}

bool SFML_Linkage::ShowAddPatient(Storage<Patient*>& patients, Admin* a)
{
    int count = 0;
    window.clear(bgColor);
    DrawHeader("Add Patient");

    MyString fname  = GetTextInput("First Name:", 100, 110);
    window.clear(bgColor); DrawHeader("Add Patient");
    MyString lname  = GetTextInput("Last Name:", 100, 110);

    MyString contact;
    do
    {
        window.clear(bgColor); DrawHeader("Add Patient");
        contact = GetTextInput("Contact (11 digits):", 100, 110);
        
        try
        {
            if(!Validator::ValidateContact(contact))
                throw Invalidinput("Invaid Input! (11 Digits only,Avoid any Character)");
            else
                break;
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Patient");
            ShowError(a.what());
            count++;
        }
    
    }while(count <= 3);

    if(count >= 3) return 0;
    
    window.clear(bgColor); DrawHeader("Add Patient");
    MyString Gender = GetTextInput("Enter Gender :", 100, 110);
    window.clear(bgColor); DrawHeader("Add Patient");
    MyString Age = GetTextInput("Enter Age :", 100, 110);
    window.clear(bgColor); DrawHeader("Add Patient");
    float  fee    = GetFloatInput("Balance (PKR):", 100, 110);
    
    count = 0;
    MyString pass;

    do
    {
        window.clear(bgColor); DrawHeader("Add Patient");
        pass   = GetTextInput("Create Password (min 6 chars):", 100, 110, true);
        try
        {
            if(!Validator::ValidatePassword(pass))
                throw Invalidinput("Invaid Input! Minimum 6 characters and Avoid Spaces");
            else
                break;
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Patient");
            ShowError(a.what());
            count++;
            //DrawText(a.what(),500,1000,40,Color::Red);
            continue;
        }
    
    }while(count <= 3);

    if(count >= 3) return 0;
    
    if (ShowConfirm("Add Mr. " + fname + " " + lname + "?"))
    {
        ShowSuccess("Patient ID : "+to_string(Storage<Patient*>::GetCount())+" Added successfully.");
        //doc = new Patient(id,);
        a->AddPatient(patients,fname,lname,stoi(Age),Gender,contact,pass,fee);
        return 1;
    }

    return 0;
}

void SFML_Linkage::ShowRemoveDoctor(Admin* admin,Storage<Doctor*>& Doctors)
{
    window.clear(bgColor);
    DrawHeader("Remove Doctor");

    int id = GetIntInput("Enter Doctor ID to remove:", 100, 200);
    int Dindex = 0;
    bool flag; 
    try
    {
        if(!Validator::ValidateIDinData(id,Doctors))
            throw Invalidinput("No Doctor with Such ID");
        Dindex = Doctors.GetIndex(id);

        if(Doctors[Dindex]->CheckPendingAppointments())
            throw Hospitalexception("Doctor Has Pending Appointments! ");
        
    }
    catch(Hospitalexception& a)
    {
        ShowError(a.what());
        return;
    }
    if (ShowConfirm("Remove Doctor ID: " + to_string(id) + "? This cannot be undone."))
    {
        admin->RemoveDoctor(Doctors[Dindex]);
        Doctors.RemoveById(id);
        ShowSuccess("Doctor removed successfully.");
    }
    
}
bool SFML_Linkage::ShowDischargePatient(Admin* admin,Storage<Patient*>& Patients)
{
    window.clear(bgColor);
    DrawHeader("Remove Doctor");

    int id = GetIntInput("Enter Doctor ID to remove:", 100, 200);
    int Pindex = 0;
    bool flag; 
    try
    {
        if(!Validator::ValidateIDinData(id,Patients))
            throw Invalidinput("No Patient with Such ID");
        
        Pindex = Patients.GetIndex(id);

        if(Patients[Pindex]->CheckUnpaidBills())
            throw Hospitalexception("Patient Has Unpaid Bills! ");
        
    }
    catch(Hospitalexception& a)
    {
        ShowError(a.what());
        return 0;
    }
    if (ShowConfirm("Remove Patient ID: " + to_string(id) + "? This cannot be undone."))
    {
        admin->DischargePatient(Patients[Pindex]);
        ShowSuccess("Patient removed successfully.");
        Filehandler files;
        files.SaveDischargedRecord(Patients[Pindex]);
        Patients.RemoveById(id);
        return 1;
    }
    
    return 0;
}
void SFML_Linkage::ShowPatient(Patient* p, float& y)
{
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText(to_string(p->GetID()),                          60,  y + 6, 15, textColor);
    DrawText(p->GetFirstName() + " " + p->GetLastName(),    130, y + 6, 15, textColor);
    DrawText(to_string(p->GetAge()),                         350, y + 6, 15, textColor);
    DrawText(p->GetGender(),                                 420, y + 6, 15, textColor);
    DrawText(p->GetPhoneNo(),                                520, y + 6, 15, textColor);
    DrawText(to_string((int)p->GetBalance()),                720, y + 6, 15, textColor);
    DrawDivider(y + 28);
    y += 32;
}

void SFML_Linkage::ShowAllPatient(Storage<Patient*>& patients)
{
    window.clear(bgColor);
    DrawHeader("All Patients");

    float y = 110;

    // table header
    DrawRect(50, y, 1100, 30, Color(0, 80, 120));
    DrawText("ID",      60,  y + 6, 15, accentColor);
    DrawText("Name",    130, y + 6, 15, accentColor);
    DrawText("Age",     350, y + 6, 15, accentColor);
    DrawText("Gender",  420, y + 6, 15, accentColor);
    DrawText("Contact", 520, y + 6, 15, accentColor);
    DrawText("Balance", 720, y + 6, 15, accentColor);
    y += 35;

    if (patients.GetSize() == 0)
    {
        DrawText("No patients found.", 60, y, 18, subTextColor);
    }
    else
    {
        for (int i = 0; i < patients.GetSize() && y < 730; i++)
            ShowPatient(patients[i], y);  // just draws each row
    }

    DrawText("Press any key to go back", 50, 760, 15, subTextColor);
    window.display();  // display ONCE after all rows drawn

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}
void SFML_Linkage::ShowDoctor(Doctor* doctor, float& y)
{
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText(to_string(doctor->GetID()),             60,  y + 6, 15, accentColor);
    DrawText(doctor->GetName(),           130, y + 6, 15, accentColor);
    DrawText(doctor->GetSpecialization(), 380, y + 6, 15, accentColor);
    DrawText(doctor->GetPhoneNo(),        620, y + 6, 15, accentColor);
    DrawText(to_string(doctor->GetFee()),      820, y + 6, 15, accentColor);
    y += 35;
}
void SFML_Linkage::ShowAllDoctor(Storage<Doctor*>& doctors)
{
    window.clear(bgColor);
    DrawHeader("All Doctors");

    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("ID",      60,  y + 6, 15, accentColor);
    DrawText("Name",    130, y + 6, 15, accentColor);
    DrawText("Specialization", 380, y + 6, 15, accentColor);
    DrawText("Contact", 620, y + 6, 15, accentColor);
    DrawText("Fee(PKR)",820, y + 6, 15, accentColor);
    y += 35;

    if (doctors.GetSize() == 0)
    {
        DrawText("No doctors found.", 60, y, 18, subTextColor);
    }
    else
    {
        for (int i = 0; i < doctors.GetSize() && y < 730; i++)
        {
            ShowDoctor(doctors[i], y);  // just draws each row
            DrawDivider(y + 28);
            y += 32;
        }
        // total count
        DrawText("Total Doctors: " + to_string(doctors.GetSize()), 60, y + 10, 16, successColor);
    }

    DrawText("Press any key to go back", 50, 760, 15, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}
void SFML_Linkage::ShowAppointment(Appointment* a, float& y)
{
    DrawRect(50, y, 1100, 28, Color(255,255,255,5));
    DrawText(to_string(a->GetID()),                                    60,  y + 4, 15, textColor);
    DrawText(a->GetPatient()->GetName() ,   130, y + 4, 15, textColor);
    DrawText("Dr. " + a->GetDoctor()->GetName(),330, y + 4, 15, textColor);
    DrawText(a->GetDate().GetString(),                                 530, y + 4, 15, textColor);
    DrawText(a->GetTime().GetString(),                                 690, y + 4, 15, textColor);
    DrawText(a->GetAppointmentStatus().GetString(),                     800, y + 4, 15, textColor);

}
void SFML_Linkage::ShowAllAppointments(Storage<Appointment*>& appointments)
{
    window.clear(bgColor);
    DrawHeader("All Appointments");

    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("ID",      60,  y + 6, 15, accentColor);
    DrawText("Patient", 130, y + 6, 15, accentColor);
    DrawText("Doctor",  330, y + 6, 15, accentColor);
    DrawText("Date",    530, y + 6, 15, accentColor);
    DrawText("Time",    690, y + 6, 15, accentColor);
    DrawText("Status",  800, y + 6, 15, accentColor);
    y += 35;

    if(appointments.GetSize() != 0)
    {
        for (int i = 0; i < appointments.GetSize(); i++)
        {
            if(appointments[i] != nullptr)
            {
                ShowAppointment(appointments[i], y);
                DrawDivider(y + 28);
                y += 32;
            }   
        }
    }
    DrawText("Total Appointments : " + to_string(appointments.GetSize()), 60, y + 10, 16, successColor);

    DrawText("Press any key to go back", 60, y + 35, 16, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}
void SFML_Linkage::ShowBill(Bill* b, float& y)
{
    DrawRect(50, y, 1100, 28, Color(255,255,255,5));
    DrawText(to_string(b->GetID()),                                    60,  y + 4, 15, textColor);
    DrawText(b->GetPatient()->GetName(),   160, y + 4, 15, textColor);
    DrawText("PKR " + to_string((int)b->GetAmount()),                 450, y + 4, 15, textColor);
    DrawText(b->GetDate().GetString(),                                 650, y + 4, 15, textColor);
}

void SFML_Linkage::ShowUnpaidBills(Storage<Bill*>& bills)
{
    window.clear(bgColor);
    DrawHeader("Unpaid Bills");

    float y = 110;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Bill ID",  60,  y + 6, 15, accentColor);
    DrawText("Patient",  160, y + 6, 15, accentColor);
    DrawText("Amount",   450, y + 6, 15, accentColor);
    DrawText("Date",     650, y + 6, 15, accentColor);
    y += 35;

    if(bills.GetSize() != 0)
    {
        for (int i = 0; i < bills.GetSize(); i++)
        {
            if (Validator::ValidateToLowerString("unpaid", bills[i]->GetPaymentStatus().GetString()))
            {
                if(bills[i] != nullptr)
                {
                    ShowBill(bills[i], y);
                    DrawDivider(y + 28);
                    y += 32;
                }
            }
        }
    }
    DrawText("Total Bills : " + to_string(bills.GetSize()), 60, y + 10, 16, successColor);
    
    DrawText("Press any key to go back", 60, y + 35, 16, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}

void SFML_Linkage::ShowSecurityLog(Storage<SecurityLog*>& SecuityBreach)
{
    window.clear(bgColor);
    DrawHeader("Security Log");

    float y = 110;  // float not int

    if (SecuityBreach.GetSize() == 0)
    {
        DrawText("No security events logged.", 60, y, 20, subTextColor);
    }
    else
    {
        DrawRect(50, y, 1100, 30, panelColor);
        DrawText("Log ID",    60,  y + 6, 15, accentColor);
        DrawText("User ID",   150, y + 6, 15, accentColor);
        DrawText("User Type", 260, y + 6, 15, accentColor);
        DrawText("Time",      350, y + 6, 15, accentColor);
        DrawText("Date",      500, y + 6, 15, accentColor);
        DrawText("Status",    650, y + 6, 15, accentColor);
        y += 35;

        for (int i = 0; i < SecuityBreach.GetSize() && y < 730; i++)
        {
            // check for null pointer
            if (SecuityBreach[i] != nullptr)
            {

                Color rowCol = (i % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
                DrawRect(50, y, 1100, 28, rowCol);

                DrawText(to_string(SecuityBreach[i]->GetLogID()),                    60,  y + 4, 15, textColor);
                DrawText(to_string(SecuityBreach[i]->GetID()),                       150, y + 4, 15, textColor);
                DrawText(string(SecuityBreach[i]->GetUserType().GetString()),         260, y + 4, 15, textColor);
                DrawText(string(SecuityBreach[i]->GetTime().GetString()),             350, y + 4, 15, textColor);
                DrawText(string(SecuityBreach[i]->GetDate().GetString()),             500, y + 4, 15, textColor);

                // color status
                string status = string(SecuityBreach[i]->GetStatus().GetString());
                Color  sCol   = status == "Failed Login Attempt" ? errorColor : warningColor;
                DrawText(status, 650, y + 4, 15, sCol);

                DrawDivider(y + 28);
                y += 32;
        
            }    
        }
    }

    DrawText("Total Records: " + to_string(SecuityBreach.GetSize()), 60, y + 10, 16, successColor);
    DrawText("Press any key to go back", 60, 760, 15, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}

void SFML_Linkage::ShowDailyReport(Admin* a)
{
    window.clear(bgColor);
    DrawHeader("Daily Report");

    float y = 110;
    DrawText("Today's Summary", 60, y, 24, accentColor);
    y += 40;

    DrawDivider(y); y += 15;
    int totalAppointments = a->GetTotalAppointmentsToday();
    int unpaidBillsCount = a->GetUnpaidBillsCount();
    // placeholders — connect to your report logic
    DrawInfoBox("Total Appointments Today", to_string(totalAppointments), 60,  y);
    DrawInfoBox("Unpaid Bills Count",       to_string(unpaidBillsCount), 420, y + 50);
    DrawInfoBox("Total Security Breaches",       to_string(Storage<SecurityLog*>::GetCount()), 620, y + 100);
    
    y += 80;

    DrawDivider(y); y += 15;

    DrawText("Press any key to go back", 60, 760, 15, subTextColor);

    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
    }
}