#include"GUI.h"

#include<iostream>
#include<cstdlib>
#include<fstream>
#include<algorithm>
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
//
//  Fixed logical canvas: 1920 x 1080  (matches ThinkPad X390 FHD panel).
//  The OS window is created at the desktop's full resolution and the
//  sf::View maps our 1920x1080 design space onto it, so every Draw*
//  call keeps working with the same coordinates regardless of the
//  actual pixel count reported by the hardware.

SFML_Linkage::SFML_Linkage()
{
    // ── logical design dimensions ────────────
    const float designW = 1920.f;
    const float designH = 1080.f;

    VideoMode desktop = VideoMode::getDesktopMode();

    // Create a borderless window that fills the whole screen
    window.create(
        VideoMode(desktop.width, desktop.height),
        "MediCore Hospital Management System",
        Style::Fullscreen
    );
    window.setFramerateLimit(60);

    // Lock coordinate space to 1920x1080 so all Draw* calls
    // keep working unchanged — SFML scales to fit automatically.
    window.setView(View(FloatRect(0.f, 0.f, designW, designH)));

    // ── theme colours ────────────────────────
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

    if (!Validator::ValidateFont(font))
        throw Filenotfound("DejaVuSans.ttf");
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
    Vector2i pixelPos = Mouse::getPosition(window);
    Vector2f mouse    = window.mapPixelToCoords(pixelPos);
    return mouse.x >= x && mouse.x <= x + w && mouse.y >= y && mouse.y <= y + h;
}

void SFML_Linkage::DrawCenteredText(const string& str, float y, int size, Color col)
{
    Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(col);
    // Centre against the 1920-wide logical canvas
    float x = (1920.f - text.getLocalBounds().width) / 2.f;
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
    DrawRect(x + 4, y + 4, w, h, Color(0, 0, 0, 60));
    DrawRect(x, y, w, h, col, 1, Color(255, 255, 255, 40));

    Text text;
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(22);
    text.setFillColor(Color::White);
    float tx = x + (w - text.getLocalBounds().width)  / 2.f;
    float ty = y + (h - text.getLocalBounds().height) / 2.f - 4.f;
    text.setPosition(tx, ty);
    window.draw(text);
}

void SFML_Linkage::DrawHeader(const string& title, const string& subtitle)
{
    DrawRect(0, 0, 1920, 90, panelColor);
    DrawRect(0, 88, 1920, 2, accentColor);
    DrawText("MediCore", 40, 24, 32, accentColor);
    DrawCenteredText(title, 22, 32, textColor);
    if (!subtitle.empty())
        DrawCenteredText(subtitle, 100, 20, subTextColor);
}

void SFML_Linkage::DrawDivider(float y)
{
    DrawRect(70, y, 1780, 1, Color(255, 255, 255, 25));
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
    DrawText(status, x, y + 4, 18, col);
}

void SFML_Linkage::DrawInfoBox(const string& label, const string& value,float x, float y)
{
    DrawRect(x, y, 440, 75, panelColor, 1, Color(255,255,255,20));
    DrawText(label, x + 15, y + 10, 17, subTextColor);
    DrawText(value, x + 15, y + 36, 24, textColor);
}

Color SFML_Linkage::GetAccentColor() { return accentColor; }

// ─────────────────────────────────────────────
//  INPUT
// ─────────────────────────────────────────────

string SFML_Linkage::GetTextInput(const string& prompt, float x, float y,bool isPassword)
{
    string input;
    bool   done = false;

    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::TextEntered)
            {
                if      (event.text.unicode == 8   && !input.empty()) input.pop_back();
                else if (event.text.unicode == 13)  done = true;
                else if (event.text.unicode == 27)  return "";
                else if (event.text.unicode < 128)  input += static_cast<char>(event.text.unicode);
            }
        }

        DrawText(prompt, x, y, 22, accentColor);
        DrawRect(x, y + 36, 620, 50, Color(30, 45, 70), 2, accentColor);
        string display = isPassword ? string(input.size(), '*') + "|" : input + "|";
        DrawText(display, x + 12, y + 46, 22, textColor);
        DrawText("Enter = confirm     Esc = cancel", x, y + 98, 16, subTextColor);

        window.display();
    }
    return input;
}

int SFML_Linkage::GetIntInput(const string& prompt, float x, float y)
{
    string input;
    bool   done = false;

    while (window.isOpen() && !done)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::TextEntered)
            {
                if      (event.text.unicode == 8   && !input.empty()) input.pop_back();
                else if (event.text.unicode == 13  && !input.empty()) done = true;
                else if (event.text.unicode >= 48  && event.text.unicode <= 57)
                    input += static_cast<char>(event.text.unicode);
            }
        }

        DrawText(prompt, x, y, 22, accentColor);
        DrawRect(x, y + 36, 380, 50, Color(30, 45, 70), 2, accentColor);
        DrawText(input + "|", x + 12, y + 46, 22, textColor);
        DrawText("Numbers only.  Enter = confirm", x, y + 98, 16, subTextColor);

        window.display();
    }

    int num = atoi(input.c_str());
    if (!Validator::ValidatePositiveNumber(num))
        throw Invalidinput("ID Should be a Positive Number");
    return num;
}

float SFML_Linkage::GetFloatInput(const string& prompt, float x, float y)
{
    string input;
    bool   done    = false;
    bool   dotUsed = false;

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

        DrawText(prompt, x, y, 22, accentColor);
        DrawRect(x, y + 36, 380, 50, Color(30, 45, 70), 2, accentColor);
        DrawText(input + "|", x + 12, y + 46, 22, textColor);
        DrawText("Enter amount.  Enter = confirm", x, y + 98, 16, subTextColor);

        window.display();
    }
    return atof(input.c_str());
}

// ─────────────────────────────────────────────
//  DATE HELPER
// ─────────────────────────────────────────────

Day SFML_Linkage::ShowGettingDay()
{
    int dat, mon, year;

    DrawText("Enter Date  DD / MM / YYYY :", 100, 160, 22, accentColor);
    dat  = GetIntInput("Day   :", 180, 220);
    mon  = GetIntInput("Month :", 340, 220);
    year = GetIntInput("Year  :", 520, 220);

    Day date(dat, mon, year);
    if (!Validator::ValidateDate(date))
        throw Invalidinput("Invalid Date! Use format DD-MM-YYYY.");
    return date;
}

// ─────────────────────────────────────────────
//  MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowMenu(const string& title, const string options[],int count, const string& subtitle)
{
    int   choice   = 0;
    bool  selected = false;

    float btnW   = 680.f;
    float btnH   = 64.f;
    float btnX   = (1920.f - btnW) / 2.f;
    float gap    = 14.f;
    float startY = subtitle.empty() ? 140.f : 175.f;

    while (window.isOpen() && !selected)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::MouseButtonPressed)
            {
                for (int i = 0; i < count; i++)
                {
                    float btnY = startY + i * (btnH + gap);
                    if (IsMouseOver(btnX, btnY, btnW, btnH))
                    { choice = i + 1; selected = true; }
                }
            }
            if (event.type == Event::TextEntered)
            {
                if (event.text.unicode >= 49 && event.text.unicode <= 57)
                {
                    int num = event.text.unicode - 48;
                    if (num <= count) { choice = num; selected = true; }
                }
            }
            // Escape closes if caller wants it (last option)
            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Escape)
            { choice = count; selected = true; }
        }

        window.clear(bgColor);
        DrawHeader(title, subtitle);

        for (int i = 0; i < count; i++)
        {
            float btnY = startY + i * (btnH + gap);
            Color col;
            if (i == count - 1)
                col = IsMouseOver(btnX, btnY, btnW, btnH)
                    ? Color(220, 60, 60) : Color(150, 35, 35);
            else
                col = IsMouseOver(btnX, btnY, btnW, btnH)
                    ? buttonHover : buttonColor;

            DrawButton(to_string(i + 1) + ".  " + options[i],
                       btnX, btnY, btnW, btnH, col);
        }

        DrawCenteredText("Press number key or click to select",
                         startY + count * (btnH + gap) + 16, 17, subTextColor);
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
    int count = 0;

    window.clear(bgColor);
    DrawHeader(role + " Login", "Enter your credentials");
    DrawRect(560, 160, 800, 100, panelColor, 1, accentColor);
    DrawText("Role: " + role, 590, 178, 22, accentColor);
    DrawText("Enter your ID and Password to continue", 590, 212, 18, subTextColor);
    window.display();

    outID = GetIntInput("Enter " + role + " ID:", 560, 330);

    do
    {
        window.clear(bgColor);
        DrawHeader(role + " Login", "Enter your credentials");
        DrawText("ID: " + to_string(outID), 560, 300, 22, accentColor);
        window.display();

        outPassword = GetTextInput("Enter Password:", 560, 370, true);

        try
        {
            if (!Validator::ValidatePassword(outPassword))
                throw Invalidinput("Invalid password. Minimum 6 characters required.");
            else
                break;
        }
        catch (Invalidinput& e)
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
            if (event.type == Event::Closed)             window.close();
            if (event.type == Event::KeyPressed)         done = true;
            if (event.type == Event::MouseButtonPressed) done = true;
        }
        window.clear(bgColor);
        DrawHeader("Success");
        DrawRect(360, 340, 1200, 160, panelColor, 2, successColor);
        DrawCenteredText(msg, 395, 26, successColor);
        DrawCenteredText("Press any key or click to continue", 510, 18, subTextColor);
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
        DrawRect(360, 340, 1200, 160, panelColor, 2, errorColor);
        DrawCenteredText(msg, 395, 26, errorColor);
        DrawCenteredText("Press any key or click to continue", 510, 18, subTextColor);
        window.display();
    }
}

bool SFML_Linkage::ShowConfirm(const string& msg)
{
    bool result = false;
    bool done   = false;

    float btnY = 520;
    float yesX = 580, noX = 1060;
    float btnW = 240, btnH = 62;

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
        DrawRect(360, 310, 1200, 150, panelColor, 1, accentColor);
        DrawCenteredText(msg, 365, 26, textColor);

        Color yesCol = IsMouseOver(yesX, btnY, btnW, btnH)
                     ? successColor : Color(0, 140, 80);
        Color noCol  = IsMouseOver(noX,  btnY, btnW, btnH)
                     ? Color(220, 60, 60) : Color(150, 35, 35);

        DrawButton("Y  Yes", yesX, btnY, btnW, btnH, yesCol);
        DrawButton("N  No",  noX,  btnY, btnW, btnH, noCol);
        DrawCenteredText("Press Y or N", 600, 18, subTextColor);
        window.display();
    }
    return result;
}

// ─────────────────────────────────────────────
//  INFO BARS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowPatientInfoBar(Patient* p)
{
    DrawRect(0, 90, 1920, 48, Color(10, 40, 30));
    DrawText("ID: " + to_string(p->GetID()),     25,  100, 18, subTextColor);
    DrawText("Patient: " + p->GetName(),          200, 100, 18, textColor);
    float balance = p->GetBalance();
    Color balCol  = balance > 0 ? successColor : errorColor;
    DrawText("Balance: PKR " + to_string((int)balance), 1500, 100, 18, balCol);
    DrawRect(0, 138, 1920, 1, accentColor);
}

void SFML_Linkage::ShowDoctorInfoBar(Doctor* d)
{
    DrawRect(0, 90, 1920, 48, Color(10, 30, 50));
    DrawText("ID: " + to_string(d->GetID()),           25,  100, 18, subTextColor);
    DrawText("Dr. " + d->GetName(),                    200, 100, 18, textColor);
    DrawText("Specialization: " + d->GetSpecialization(), 700, 100, 18, accentColor);
    DrawText("Fee: PKR " + to_string((int)d->GetFee()),1550, 100, 18, warningColor);
    DrawRect(0, 138, 1920, 1, accentColor);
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
    return ShowMenu("Patient Menu", options, 8, "Welcome, " + p->GetName());
}

// ─────────────────────────────────────────────
//  TIME SLOT SELECTOR
// ─────────────────────────────────────────────

TimeSlot SFML_Linkage::ShowAvailableSlotsofDay(Storage<TimeSlot>* availableSlots,const MyString& doctorName,Day& date)
{
    const char* slotLabels[] = {
        "09:00 AM","10:00 AM","11:00 AM","12:00 PM",
        "01:00 PM","02:00 PM","03:00 PM","04:00 PM"
    };
    const int slotHours[]   = { 9, 10, 11, 12, 13, 14, 15, 16 };
    const int slotMinutes[] = { 0,  0,  0,  0,  0,  0,  0,  0 };
    const int totalSlots    = 8;

    int  selected  = -1;
    bool confirmed = false;

    // Layout: 4 cards per row, 2 rows
    float startX = 120.f;
    float startY = 230.f;
    float slotW  = 410.f;
    float slotH  = 110.f;
    float gapX   = 30.f;
    float gapY   = 24.f;
    int   perRow = 4;

    while (window.isOpen() && !confirmed)
    {
        window.clear(bgColor);
        DrawHeader("Select Time Slot",
                   "Dr. " + doctorName + "  |  " + date.GetString());
        DrawCenteredText("Click an available slot then confirm", 118, 17, subTextColor);

        DrawRect(0, 144, 1920, 42, Color(15, 35, 60));
        DrawText("Available: " + to_string(availableSlots->GetSize()) + " / 8",
                 40, 154, 17, successColor);
        DrawText("Grey = already booked", 1580, 154, 16, subTextColor);

        for (int i = 0; i < totalSlots; i++)
        {
            int   row = i / perRow;
            int   col = i % perRow;
            float x   = startX + col * (slotW + gapX);
            float y   = startY + row * (slotH + gapY);

            bool available = false;
            for (int j = 0; j < availableSlots->GetSize(); j++)
            {
                if ((*availableSlots)[j]->GetHours()   == slotHours[i] &&
                    (*availableSlots)[j]->GetMinutes() == slotMinutes[i])
                { available = true; break; }
            }

            bool isHovered  = IsMouseOver(x, y, slotW, slotH) && available;
            bool isSelected = (selected == i);

            Color cardBg, cardBorder, timeCol, labelCol;
            if (!available)
            {
                cardBg = Color(30,30,40); cardBorder = Color(60,60,70);
                timeCol = Color(70,70,80); labelCol = Color(70,70,80);
            }
            else if (isSelected)
            {
                cardBg = Color(0,80,60); cardBorder = successColor;
                timeCol = Color::White;  labelCol = successColor;
            }
            else if (isHovered)
            {
                cardBg = Color(0,60,100); cardBorder = accentColor;
                timeCol = Color(220,240,255); labelCol = accentColor;
            }
            else
            {
                cardBg = panelColor; cardBorder = Color(60,100,140);
                timeCol = textColor; labelCol = subTextColor;
            }

            DrawRect(x+4, y+4, slotW, slotH, Color(0,0,0,60));
            DrawRect(x, y, slotW, slotH, cardBg, 2, cardBorder);
            DrawRect(x+12, y+12, 42, 42,
                     Color(cardBorder.r, cardBorder.g, cardBorder.b, 60));
            DrawText("O", x+22, y+17, 20, cardBorder);
            DrawText(string(slotLabels[i]), x+65, y+14, 26, timeCol);
            DrawText("60 min", x + slotW - 80, y + slotH - 26, 14, labelCol);

            if (!available)
            {
                DrawRect(x+12, y+68, 110, 26, Color(80,30,30,120), 1, Color(150,50,50));
                DrawText("BOOKED", x+22, y+72, 15, Color(200,80,80));
            }
            else if (isSelected)
            {
                DrawRect(x+12, y+68, 140, 26, Color(0,100,70,150), 1, successColor);
                DrawText("SELECTED  v", x+18, y+72, 15, successColor);
            }
            else
            {
                DrawRect(x+12, y+68, 120, 26, Color(0,60,40,100), 1, Color(0,150,100));
                DrawText("AVAILABLE", x+22, y+72, 15, Color(0,180,120));
            }
        }

        // ── Confirm button ───────────────────────
        float confirmX = 740.f, confirmY = 580.f;
        float confirmW = 440.f, confirmH = 66.f;

        if (selected != -1)
        {
            Color btnCol = IsMouseOver(confirmX, confirmY, confirmW, confirmH)
                         ? Color(0,180,120) : Color(0,140,90);
            DrawRect(confirmX+4, confirmY+4, confirmW, confirmH, Color(0,0,0,60));
            DrawRect(confirmX, confirmY, confirmW, confirmH, btnCol, 2, successColor);
            string lbl = "Confirm " + string(slotLabels[selected]);
            Text t; t.setFont(font); t.setString(lbl);
            t.setCharacterSize(22); t.setFillColor(Color::White);
            float tx = confirmX + (confirmW - t.getLocalBounds().width) / 2;
            t.setPosition(tx, confirmY + 20); window.draw(t);
        }
        else
        {
            DrawRect(confirmX, confirmY, confirmW, confirmH,
                     Color(35,35,45), 1, Color(60,60,70));
            DrawCenteredText("Please select a time slot first",
                             confirmY + 22, 20, Color(80,80,90));
        }

        DrawCenteredText("You must select an available slot to continue",
                         confirmY + 82, 16, subTextColor);
        window.display();

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Return && selected != -1)
                confirmed = true;

            if (event.type == Event::MouseButtonPressed)
            {
                if (selected != -1 && IsMouseOver(confirmX, confirmY, confirmW, confirmH))
                { confirmed = true; break; }

                for (int i = 0; i < totalSlots; i++)
                {
                    int   row = i / perRow;
                    int   col = i % perRow;
                    float x   = startX + col * (slotW + gapX);
                    float y   = startY + row * (slotH + gapY);

                    if (IsMouseOver(x, y, slotW, slotH))
                    {
                        bool available = false;
                        for (int j = 0; j < availableSlots->GetSize(); j++)
                            if ((*availableSlots)[j]->GetHours()   == slotHours[i] &&
                                (*availableSlots)[j]->GetMinutes() == slotMinutes[i])
                            { available = true; break; }

                        if (available)
                            selected = (selected == i) ? -1 : i;
                    }
                }
            }
        }
    }
    return TimeSlot(slotHours[selected], slotMinutes[selected]);
}

// ─────────────────────────────────────────────
//  BOOK APPOINTMENT
// ─────────────────────────────────────────────

int SFML_Linkage::ShowBookAppointment(Storage<Doctor>& Doctors, Patient* patient,TimeSlot& time, Day& date)
{
    int  count  = 0;
    bool flag   = true;
    int  Dindex = -1, Did = 0;
    float y     = 155;

    // ── Step 1: Get Specialization ───────────
    
    window.clear(bgColor);
    DrawHeader("Book Appointment", "Step 1 of 3 — Select Specialization");
    ShowPatientInfoBar(patient);

    DrawRect(130, 160, 1660, 60, Color(15, 35, 60), 1, accentColor);
    DrawText("Enter the specialization of the doctor you want to see.", 150, 178, 17, subTextColor);
    window.display();

    string    spec = GetTextInput("Enter Doctor's Specialization:", 680, 290);
    MyString  Specialization = spec;

    // ── Step 2: Select Doctor ────────────────
    count = 0;
    do
    {
        flag = true;
        y    = 155;

        window.clear(bgColor);
        DrawHeader("Book Appointment", "Step 2 of 3 — Select Doctor");
        ShowPatientInfoBar(patient);

        // show matching doctors
        bool found = ShowDoctorsBySpecialization(Doctors, Specialization, y);

        if (!found)
        {
            ShowError("No doctors found for specialization: " + spec);
            return 0;
        }

        // input area below the list
        DrawRect(130, y + 40, 1660, 60, Color(15, 35, 60), 1, accentColor);
        DrawText("Enter the Doctor ID from the list above to book your appointment.", 150, y + 55, 17, subTextColor);
        window.display();

        Did    = GetIntInput("Enter Doctor ID:", 680, y + 140);
        Dindex = -1;
        flag   = true;

        try
        {
            if (!Validator::ValidateIDinData(Did, Doctors))
                throw Invalidinput("Doctor ID does not exist.");

            Dindex = Doctors.GetIndex(Did);

            if (!Validator::ValidateToLowerString(Specialization,Doctors[Dindex]->GetSpecialization()))
                throw Invalidinput("This doctor does not have the required specialization.");
        }
        catch (Hospitalexception& a)
        {
            ShowError(a.what());
            count++;
            flag = false;
        }

    } while (count < 3 && !flag);

    if (count >= 3 && !flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        return 0;
    }

    Doctor* doctor = Doctors[Dindex];

    // ── Step 3: Select Date ──────────────────
    count = 0;
    do
    {
        flag = true;
        window.clear(bgColor);
        DrawHeader("Book Appointment", "Step 3 of 3 — Choose Date & Time");
        ShowPatientInfoBar(patient);
        ShowDoctorSummaryBox(doctor);
        DrawText("Your Balance: PKR " + to_string((int)patient->GetBalance()), 950, 232, 17, patient->GetBalance() >= doctor->GetFee() ? successColor : errorColor);

        DrawRect(130, 270, 1660, 55, Color(15, 35, 60), 1, accentColor);
        DrawText("Enter appointment date  (DD / MM / YYYY):", 150, 285, 17, subTextColor);
        window.display();

        try
        {
            // get day
            int dat  = GetIntInput("Day   (DD):", 280, 380);

            window.clear(bgColor);
            DrawHeader("Book Appointment", "Step 3 of 3 — Choose Date & Time");
            ShowPatientInfoBar(patient);
                
            ShowDoctorSummaryBox(doctor);
            DrawText("Your Balance: PKR " + to_string((int)patient->GetBalance()), 950, 232, 17, patient->GetBalance() >= doctor->GetFee() ? successColor : errorColor);
            DrawRect(130, 270, 1660, 55, Color(15, 35, 60), 1, accentColor);
            DrawText("Enter appointment date  (DD / MM / YYYY):", 150, 285, 17, subTextColor);
            
            DrawText("Day   (DD)",280,380, 22, accentColor);
            DrawRect(280,416,380,50,Color(30, 45, 70), 2, accentColor);
            if(dat > 9)
                DrawText(to_string(dat), 295,428, 22, textColor);
            else
                DrawText('0' + to_string(dat), 295,428, 22, textColor);

            window.display();

            int mon  = GetIntInput("Month (MM):", 700, 380);

            window.clear(bgColor);
            DrawHeader("Book Appointment", "Step 3 of 3 — Choose Date & Time");
            ShowPatientInfoBar(patient);

            ShowDoctorSummaryBox(doctor);
            DrawText("Your Balance: PKR " + to_string((int)patient->GetBalance()), 950, 232, 17, patient->GetBalance() >= doctor->GetFee() ? successColor : errorColor);

            DrawRect(130, 270, 1660, 55, Color(15, 35, 60), 1, accentColor);
            DrawText("Enter appointment date  (DD / MM / YYYY):", 150, 285, 17, subTextColor);
            
            DrawText("Day   (DD)",280,380, 22, accentColor);
            DrawRect(280,416,380,50,Color(30, 45, 70), 2, accentColor);
            
            if(dat > 9)
                DrawText(to_string(dat), 295,428, 22, textColor);
            else
                DrawText('0' + to_string(dat), 295,428, 22, textColor);

            DrawText("Month   (MM)",700,380, 22, accentColor);
            DrawRect(700,416,380,50,Color(30, 45, 70), 2, accentColor);
            if(mon > 9)
                DrawText(to_string(mon), 712 ,428, 22, textColor);
            else
                DrawText('0' + to_string(mon), 712 ,428, 22, textColor);

            window.display();

            int year = GetIntInput("Year (YYYY):", 1120, 380);

            date = Day(dat, mon, year);
            if (!Validator::ValidateDate(date))
                throw Invalidinput("Invalid date. Please enter a valid future date.");
        }
        catch (Hospitalexception& e)
        {
            ShowError(e.what());
            flag = false;
            count++;
        }

    } while (count < 3 && !flag);

    if (count >= 3 && !flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        return 0;
    }

    // ── Step 4: Select Time Slot ─────────────
    Storage<TimeSlot>* availableSlots = doctor->GetAvailableSlotsofDay(date);
    count = 0;

    do
    {
        flag = true;
        try
        {
            time = ShowAvailableSlotsofDay(availableSlots,doctor->GetLastName(), date);

            if (doctor->IsSlotBooked(time, date))
                throw SlotUnavailable(time, date);

            if (patient->GetBalance() < doctor->GetFee())
                throw Insufficientfunds(patient->GetBalance(), doctor->GetFee());
        }
        catch (Hospitalexception& e)
        {
            ShowError(e.what());
            flag = false;
            count++;
        }

    } while (count < 3 && !flag);

    delete availableSlots;
    availableSlots = nullptr;

    if (count >= 3 && !flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        return 0;
    }

    // ── Final Confirm ────────────────────────
    window.clear(bgColor);
    DrawHeader("Book Appointment", "Confirm Your Booking");
    ShowPatientInfoBar(patient);

    // booking summary card
    float cX = 380, cY = 180, cW = 1160, cH = 400;
    DrawRect(cX+5, cY+5, cW, cH, Color(0,0,0,80));
    DrawRect(cX, cY, cW, cH, panelColor, 2, accentColor);

    // card header
    DrawRect(cX, cY, cW, 56, Color(15, 60, 100));
    DrawText("Appointment Summary", cX+24, cY+16, 22, Color::White);

    cY += 56;
    DrawRect(cX, cY, cW, 56, Color(235,240,250,20));
    DrawText("Doctor:",  cX+24, cY+8,  16, subTextColor);
    DrawText("Dr. " + doctor->GetName(), cX+24, cY+28, 22, textColor);
    DrawText(doctor->GetSpecialization(), cX+600, cY+28, 20, accentColor);

    cY += 56;
    DrawRect(cX, cY, cW, 56, Color(20,35,55));
    DrawText("Date:",    cX+24, cY+8, 16, subTextColor);
    DrawText(date.GetString(), cX+24, cY+28, 22, textColor);
    DrawText("Time: " + time.GetString(), cX+600, cY+28, 22, accentColor);

    cY += 56;
    DrawRect(cX, cY, cW, 56, Color(235,240,250,20));
    DrawText("Patient:", cX+24, cY+8, 16, subTextColor);
    DrawText(patient->GetName(), cX+24, cY+28, 22, textColor);
    DrawText("ID: " + to_string(patient->GetID()), cX+600, cY+28, 20, subTextColor);

    cY += 56;
    DrawRect(cX, cY, cW, 56, Color(0,60,40));
    DrawText("Fee:",     cX+24, cY+8, 16, subTextColor);
    DrawText("PKR " + to_string((int)doctor->GetFee()), cX+24, cY+28, 26, successColor);
    DrawText("Balance : PKR " + to_string((int)(patient->GetBalance())),cX+600, cY+28, 20, subTextColor);

    // confirm / cancel buttons
    float btnY = cY + 100;
    Color confCol = IsMouseOver(480, btnY, 340, 66) ? Color(0,180,120) : Color(0,140,90);
    Color cancCol = IsMouseOver(1100, btnY, 300, 66) ? Color(180,40,40) : Color(130,30,30);

    DrawRect(483, btnY+4, 340, 66, Color(0,0,0,60));
    DrawRect(480, btnY, 340, 66, confCol, 2, successColor);
    DrawButton("Confirm Booking", 480, btnY, 340, 66, confCol);
    DrawButton("Cancel",         1100, btnY, 300, 66, cancCol);

    DrawCenteredText("Y = Confirm   N = Cancel", btnY + 82, 16, subTextColor);
    window.display();

    // wait for response
    bool waiting = true;
    while (window.isOpen() && waiting)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Y)
                    return Did;
                if (event.key.code == Keyboard::N ||
                    event.key.code == Keyboard::Escape)
                { waiting = false; return 0; }
            }
            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(480, btnY, 340, 66))
                    return Did;
                if (IsMouseOver(1100, btnY, 300, 66))
                { waiting = false; return 0; }
            }
        }
    }
    return 0;
}

// ─────────────────────────────────────────────
//  CANCEL APPOINTMENT
// ─────────────────────────────────────────────

int SFML_Linkage::ShowCancelAppointment(Patient* p)
{
    int  count = 0, id, Aindex;
    bool flag  = true;
    Storage<Appointment>* appointments = p->GetMyAppointments();

    do
    {
        flag = true;
        try
        {
            window.clear(bgColor);
            DrawHeader("Cancel Appointment");
            ShowPatientInfoBar(p);
        
            bool hasPending = ShowPatientsPendingAppointments(appointments);
        
            if (!hasPending)
            {
                return 0;
            }
                    
            id = GetIntInput("Enter Appointment ID to cancel:", 130, 500);

            if (!Validator::ValidateIDinData(id, *appointments))
                throw Invalidinput("Appointment Does not Exist");

            Aindex = appointments->GetIndex(id);

            if (!Validator::ValidateToLowerString("pending",(*appointments)[Aindex]->GetAppointmentStatus()))
                throw Invalidinput("Appointment is Not Pending");
        }
        catch (Hospitalexception& e) { ShowError(e.what()); return false; }

    } while (count < 3 && !flag);

    if (ShowConfirm("Cancel appointment ID: " + to_string(id) + "?"))
    {
        if(!p->CancelAppointment(id))
            ShowSuccess("Appointment cancelled.");
        else
            ShowSuccess("Appointment cancelled. Fee Refunded");
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  VIEW MY APPOINTMENTS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowMyAppointments(Patient* p)
{
    Storage<Appointment>* apps = p->GetMyAppointments();
    ShowAllAppointments(*apps);
}

// ─────────────────────────────────────────────
//  MY BILLS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowMyBills(Patient* p)
{
    window.clear(bgColor);
    DrawHeader("My Bills");
    ShowPatientInfoBar(p);

    float y = 155;
    DrawRect(70, y, 1780, 36, Color(0,80,120));
    DrawText("Bill ID",        80,  y+9, 17, accentColor);
    DrawText("Patient",       250,  y+9, 17, accentColor);
    DrawText("Amount (PKR)",  700,  y+9, 17, accentColor);
    DrawText("Status",        1000,  y+9, 17, accentColor);
    DrawText("Date",         1300,  y+9, 17, accentColor);
    y += 36;

    Storage<Bill>* bills = p->GetMyBills();
    for (int i = 0; i < bills->GetSize(); i++)
    {
        ShowBill((*bills)[i], y);
        DrawDivider(y + 34);
        y += 38;
    }

    DrawText("Total Bills: " + to_string(bills->GetSize()),
             80, y + 14, 18, successColor);
    DrawText("Press any key to go back", 80, y + 50, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  PAY BILL
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowPayBill(Patient* p)
{
    int  id = 0, count = 0, Bindex = -1;
    bool flag = false;

    Storage<Bill>* bills = p->GetMyBills();

    // check if any unpaid bills exist first
    int unpaidCount = 0;
    for (int i = 0; i < bills->GetSize(); i++)
        if (Validator::ValidateToLowerString("unpaid", (*bills)[i]->GetPaymentStatus()))
            unpaidCount++;

    if (unpaidCount == 0)
    {
        ShowError("You have no unpaid bills.");
        return false;
    }

    do
    {
        flag = true;

        // ── Draw everything fresh each loop ──────
        window.clear(bgColor);
        DrawHeader("Pay Bill", "Select a bill to pay");
        ShowPatientInfoBar(p);

        // ── Unpaid bills table ───────────────────
        float y = 155;
        DrawRect(70, y, 1780, 36, Color(0, 80, 120));
        DrawText("Bill ID",     80,  y+9, 17, accentColor);
        DrawText("Appt ID",    260,  y+9, 17, accentColor);
        DrawText("Amount(PKR)",480,  y+9, 17, accentColor);
        DrawText("Date",       780,  y+9, 17, accentColor);
        DrawText("Status",    1080,  y+9, 17, accentColor);
        y += 36;

        for (int i = 0; i < bills->GetSize() && y < 700; i++)
        {
            Bill* b = (*bills)[i];
            if (!Validator::ValidateToLowerString("unpaid", b->GetPaymentStatus()))
                continue;

            Color rowCol = (i % 2 == 0) ? Color(20, 32, 55) : Color(15, 25, 44);
            DrawRect(70, y, 1780, 40, rowCol, 1, Color(40, 60, 90));

            DrawText(to_string(b->GetID()),              80,  y+10, 17, textColor);
            DrawText(to_string(b->GetAppointment()->GetID()), 260, y+10, 17, textColor);
            DrawText(to_string((int)b->GetAmount()),    480,  y+10, 17, errorColor);
            DrawText(b->GetDate().GetString(),          780,  y+10, 17, textColor);

            // unpaid badge
            DrawRect(1070, y+8, 110, 26, Color(80,30,30,120), 1, Color(150,50,50));
            DrawText("UNPAID", 1082, y+12, 15, Color(200, 80, 80));

            DrawDivider(y + 40);
            y += 44;
        }

        // ── Balance info box ─────────────────────
        DrawRect(70, y + 14, 860, 70, panelColor, 1, accentColor);
        DrawText("Your Balance:",   90, y+22, 16, subTextColor);
        DrawText("PKR " + to_string((int)p->GetBalance()),
                 90, y+44, 24,
                 p->GetBalance() > 0 ? successColor : errorColor);

        DrawRect(950, y + 14, 900, 70, panelColor, 1, Color(255,255,255,20));
        DrawText("Unpaid Bills Count:", 970, y+22, 16, subTextColor);
        DrawText(to_string(unpaidCount) + " bill(s) pending",
                 970, y+44, 22, warningColor);

        y += 100;

        // ── Input area ───────────────────────────
        DrawRect(70, y, 1780, 55, Color(15, 35, 60), 1, accentColor);
        DrawText("Enter the Bill ID from the table above to pay it.",
                 90, y+16, 17, subTextColor);

        window.display();

        // get input — no clear inside GetIntInput since header stays
        try
        {
            id = GetIntInput("Bill ID to pay:", 680, y + 80);

            if (!Validator::ValidateIDinData(id, *bills))
                throw Invalidinput("Bill ID does not exist.");

            Bindex = bills->GetIndex(id);

            if (!Validator::ValidateToLowerString("unpaid",
                    (*bills)[Bindex]->GetPaymentStatus()))
                throw Invalidinput("This bill is already paid.");

            if (p->GetBalance() < (*bills)[Bindex]->GetAmount())
                throw Insufficientfunds(p->GetBalance(),(*bills)[Bindex]->GetAmount());
        }
        catch (Hospitalexception& e)
        {
            ShowError(e.what());
            count++;
            flag = false;
        }

    } while (count < 3 && !flag);

    if (!flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        return false;
    }

    // ── Confirm screen ───────────────────────
    Bill* selectedBill = (*bills)[Bindex];

    window.clear(bgColor);
    DrawHeader("Pay Bill", "Confirm Payment");
    ShowPatientInfoBar(p);

    float cX = 380, cY = 200, cW = 1160, cH = 360;
    DrawRect(cX+5, cY+5, cW, cH, Color(0,0,0,80));
    DrawRect(cX, cY, cW, cH, panelColor, 2, accentColor);

    // card header
    DrawRect(cX, cY, cW, 56, Color(15, 60, 100));
    DrawText("Payment Summary", cX+24, cY+16, 22, Color::White);
    cY += 56;

    DrawRect(cX, cY, cW, 56, Color(20,35,55));
    DrawText("Bill ID:",  cX+24, cY+8, 16, subTextColor);
    DrawText(to_string(selectedBill->GetID()), cX+24, cY+30, 22, textColor);
    DrawText("Appointment ID:", cX+600, cY+8, 16, subTextColor);
    DrawText(to_string(selectedBill->GetAppointment()->GetID()),
             cX+600, cY+30, 22, textColor);
    cY += 56;

    DrawRect(cX, cY, cW, 56, Color(235,240,250,20));
    DrawText("Date:",    cX+24, cY+8, 16, subTextColor);
    DrawText(selectedBill->GetDate().GetString(), cX+24, cY+30, 22, textColor);
    cY += 56;

    DrawRect(cX, cY, cW, 56, Color(0,50,30));
    DrawText("Amount to Pay:", cX+24, cY+8, 16, subTextColor);
    DrawText("PKR " + to_string((int)selectedBill->GetAmount()), cX+24, cY+30, 28, errorColor);
    DrawText("After Payment: PKR " + to_string((int)(p->GetBalance() - selectedBill->GetAmount())), cX+600, cY+30, 20, successColor);
    cY += 70;

    // buttons
    float btnY = cY + 40;
    Color payCol  = IsMouseOver(480, btnY, 340, 66) ? Color(0,180,120) : Color(0,140,90);
    Color cancCol = IsMouseOver(1100, btnY, 300, 66) ? Color(180,40,40) : Color(130,30,30);

    DrawButton("Pay Now", 480, btnY, 340, 66, payCol);
    DrawButton("Cancel",  1100, btnY, 300, 66, cancCol);
    DrawCenteredText("Y = Pay   N = Cancel", btnY + 82, 16, subTextColor);

    window.display();

    // wait for response
    bool waiting = true;
    while (window.isOpen() && waiting)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Y)
                {
                    p->PayBill(selectedBill);
                    ShowSuccess("Bill paid! Remaining Balance: PKR " +
                                to_string((int)p->GetBalance()));
                    return true;
                }
                if (event.key.code == Keyboard::N ||
                    event.key.code == Keyboard::Escape)
                { waiting = false; }
            }
            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(480, btnY, 340, 66))
                {
                    p->PayBill(selectedBill);
                    ShowSuccess("Bill paid! Remaining Balance: PKR " +
                                to_string((int)p->GetBalance()));
                    return true;
                }
                if (IsMouseOver(1100, btnY, 300, 66))
                    waiting = false;
            }
        }
    }

    return false;
}
// ─────────────────────────────────────────────
//  TOP UP
// ─────────────────────────────────────────────

void SFML_Linkage::ShowTopUp(Patient* p)
{
    window.clear(bgColor);
    DrawHeader("Top Up Balance");
    ShowPatientInfoBar(p);
    DrawInfoBox("Current Balance",
                "PKR " + to_string((int)p->GetBalance()), 740, 170);

    float amount = GetFloatInput("Enter amount to add (PKR):", 130, 340);

    if (!Validator::ValidatePositiveNumber(amount))
    { ShowError("Amount must be greater than 0."); return; }

    if (ShowConfirm("Add PKR " + to_string((int)amount) + " to your balance?"))
    {
        p->operator+=(amount);
        ShowSuccess("Balance updated. New balance: PKR " + to_string((int)p->GetBalance()));
    }
}

// ─────────────────────────────────────────────
//  PENDING APPOINTMENTS
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowPatientsPendingAppointments(Storage<Appointment>* appointments)
{
    window.clear(bgColor);
    DrawHeader("Pending Appointments");

    float y = 140;
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText("ID",          80,  y+9, 17, accentColor);
    DrawText("Doctor",     200,  y+9, 17, accentColor);
    DrawText("Date",       700,  y+9, 17, accentColor);
    DrawText("Fee (PKR)", 1100,  y+9, 17, accentColor);
    y += 36;

    int found = 0;
    for (int i = 0; i < appointments->GetSize() && y < 940; i++)
    {
        Appointment* app = (*appointments)[i];
        if (Validator::ValidateToLowerString("pending", app->GetAppointmentStatus()))
        {
            Color rowCol = (found % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
            DrawRect(70, y, 1780, 34, rowCol);
            DrawText(to_string(app->GetID()),              80,  y+7, 17, textColor);
            DrawText("Dr. " + app->GetDoctor()->GetName(), 200, y+7, 17, textColor);
            DrawText(app->GetDate().GetString(),           700, y+7, 17, textColor);
            DrawText(to_string((int)app->GetDoctor()->GetFee()), 1100, y+7, 17, textColor);
            DrawDivider(y + 34);
            y += 38; found++;
        }
    }

    if (found == 0)
        DrawText("No Pending Appointments Found.", 80, y, 20, errorColor);
    else
        DrawText(to_string(found) + " appointment(s) found", 80, y+14, 18, successColor);

    DrawText("Press any key to continue", 70, 1020, 17, subTextColor);
    window.display();

    return found > 0;
}

// ─────────────────────────────────────────────
//  MEDICAL HISTORY (patient view)
// ─────────────────────────────────────────────

void SFML_Linkage::ShowMyMedicalHistory(Patient* patient)
{
    Storage<Prescription>* prescriptions = patient->GetMyPrescriptions();

    if (prescriptions == nullptr || prescriptions->GetSize() == 0)
    {
        window.clear(bgColor);
        DrawHeader("Medical History", patient->GetName());
        DrawRect(360, 400, 1200, 120, panelColor, 1, subTextColor);
        DrawCenteredText("No medical records found.", 445, 22, subTextColor);
        DrawText("Press any key to go back", 70, 980, 18, subTextColor);
        window.display();
        bool done = false;
        while (window.isOpen() && !done)
        {
            Event e;
            while (window.pollEvent(e))
            {
                if (e.type == Event::Closed)             window.close();
                if (e.type == Event::KeyPressed)         done = true;
                if (e.type == Event::MouseButtonPressed) done = true;
            }
        }
        return;
    }

    int  total   = prescriptions->GetSize();
    int  current = 0;
    bool viewing = true;

    while (viewing && window.isOpen())
    {
        Prescription* pr = (*prescriptions)[current];
        window.clear(bgColor);
        DrawHeader("Medical History", patient->GetName());
        DrawText("Prescription " + to_string(current + 1) + " of " +
                 to_string(total), 1550, 150, 17, subTextColor);

        // ── Card ────────────────────────────────
        float cX = 100, cY = 170, cW = 1720, cH = 720;
        DrawRect(cX+5, cY+5, cW, cH, Color(0,0,0,80));
        DrawRect(cX, cY, cW, cH, Color(250,248,240), 1, Color(180,160,120));

        // letterhead
        DrawRect(cX, cY, cW, 86, Color(15,60,100));
        DrawText("MediCore Hospital",      cX+24, cY+10, 26, Color::White);
        DrawText("Excellence in Healthcare", cX+24, cY+48, 17, Color(180,210,240));
        DrawText("Rx", cX+cW-74, cY+14, 44, Color(255,220,100));

        // doctor
        DrawRect(cX, cY+86, cW, 66, Color(235,240,250));
        DrawText("Prescribing Doctor:", cX+24, cY+94, 16, Color(80,80,100));
        DrawText("Dr. " + pr->GetDoctor()->GetName(), cX+24, cY+116, 22, Color(20,60,120));
        DrawText(pr->GetDoctor()->GetSpecialization(), cX+600, cY+116, 20, Color(60,100,160));

        // patient
        DrawRect(cX, cY+152, cW, 66, Color(245,250,245));
        DrawText("Patient:",  cX+24, cY+160, 16, Color(80,100,80));
        DrawText(patient->GetName(), cX+24, cY+182, 22, Color(20,80,40));
        DrawText("ID: " + to_string(patient->GetID()), cX+600, cY+182, 20, Color(60,120,60));

        // date
        DrawRect(cX, cY+218, cW, 50, Color(230,235,245));
        DrawText("Date: " + pr->GetDate().GetString(),  cX+24, cY+230, 18, Color(60,60,80));
        DrawText("Appt ID: " + to_string(pr->GetAppointment()->GetID()),
                 cX+600, cY+230, 18, Color(60,60,80));

        // medicines
        DrawRect(cX, cY+268, cW, 220, Color(255,255,255));
        DrawRect(cX+12, cY+276, cW-24, 34, Color(200,220,240));
        DrawText("MEDICINES", cX+24, cY+282, 17, Color(20,60,120));

        float medY = cY + 318;
        for (int i = 0; i < pr->GetNumberofMedicines() && i < 6; i++)
        {
            DrawRect(cX+24, medY+8, 10, 10, Color(20,100,180));
            DrawText(string(pr->GetMedicineByIndex(i)),
                     cX+46, medY, 18, Color(30,30,30));
            medY += 34;
        }

        // notes
        DrawRect(cX, cY+488, cW, 124, Color(255,252,240));
        DrawRect(cX+12, cY+496, cW-24, 34, Color(240,220,180));
        DrawText("DOCTOR'S NOTES", cX+24, cY+502, 17, Color(120,80,20));
        DrawText(string(pr->GetNotes()), cX+24, cY+542, 18, Color(60,40,20));

        // signature
        DrawRect(cX, cY+612, cW, 62, Color(230,230,235));
        DrawRect(cX+cW-380, cY+624, 320, 1, Color(100,100,120));
        DrawText("Doctor's Signature", cX+cW-376, cY+634, 15, Color(100,100,120));

        // ── Navigation ───────────────────────────
        float navY = 920;

        if (current > 0)
        {
            Color c = IsMouseOver(100, navY, 220, 55) ? buttonHover : buttonColor;
            DrawButton("< Previous", 100, navY, 220, 55, c);
        }
        else
        {
            DrawRect(100, navY, 220, 55, Color(50,50,60));
            DrawText("< Previous", 136, navY+16, 18, Color(100,100,110));
        }

        DrawCenteredText(to_string(current+1) + " / " + to_string(total),
                         navY+16, 20, subTextColor);

        if (current < total - 1)
        {
            Color c = IsMouseOver(1600, navY, 220, 55) ? buttonHover : buttonColor;
            DrawButton("Next >", 1600, navY, 220, 55, c);
        }
        else
        {
            DrawRect(1600, navY, 220, 55, Color(50,50,60));
            DrawText("Next >", 1636, navY+16, 18, Color(100,100,110));
        }

        Color backCol = IsMouseOver(820, navY, 280, 55)
                      ? Color(180,40,40) : Color(140,30,30);
        DrawButton("Back to Menu", 820, navY, 280, 55, backCol);
        DrawCenteredText("Arrow keys or click to navigate", 988, 16, subTextColor);

        window.display();

        bool next = false;
        while (window.isOpen() && !next)
        {
            Event e;
            while (window.pollEvent(e))
            {
                if (e.type == Event::Closed) window.close();
                if (e.type == Event::KeyPressed)
                {
                    if (e.key.code == Keyboard::Right && current < total-1)
                    { current++; next = true; }
                    else if (e.key.code == Keyboard::Left && current > 0)
                    { current--; next = true; }
                    else if (e.key.code == Keyboard::Escape)
                    { viewing = false; next = true; }
                }
                if (e.type == Event::MouseButtonPressed)
                {
                    if (IsMouseOver(1600, navY, 220, 55) && current < total-1)
                    { current++; next = true; }
                    else if (IsMouseOver(100, navY, 220, 55) && current > 0)
                    { current--; next = true; }
                    else if (IsMouseOver(820, navY, 280, 55))
                    { viewing = false; next = true; }
                }
            }
        }
    }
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
    return ShowMenu("Doctor Menu", options, 6,"Dr. " + d->GetName() + " | " + d->GetSpecialization());
}

// ─────────────────────────────────────────────
//  TODAY'S APPOINTMENTS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowTodayAppointments(Doctor* doctor)
{
    window.clear(bgColor);
    DrawHeader("Today's Appointments");
    ShowDoctorInfoBar(doctor);

    float y = 155;
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText("Appt ID",       80,  y+9, 17, accentColor);
    DrawText("Patient Name", 250,  y+9, 17, accentColor);
    DrawText("Time Slot",    750,  y+9, 17, accentColor);
    DrawText("Date",        1050,  y+9, 17, accentColor);
    DrawText("Status",      1350,  y+9, 17, accentColor);
    y += 36;

    Storage<Appointment>* appointments = doctor->GetMyAppointments();
    int found = 0;

    for (int i = 0; i < appointments->GetSize(); i++)
    {
        Appointment* app = (*appointments)[i];
        if (app->GetDate() == Day::GetTodayDate() &&
            Validator::ValidateToLowerString("pending", app->GetAppointmentStatus()))
        {
            DrawRect(70, y, 1780, 36,
                     (found%2==0) ? Color(20,32,55) : Color(15,25,44));
            DrawText(to_string(app->GetID()),        80,  y+9, 17, textColor);
            DrawText(app->GetPatient()->GetName(),   250, y+9, 17, textColor);
            DrawText(app->GetTime().GetString(),     750, y+9, 17, textColor);
            DrawText(app->GetDate().GetString(),    1050, y+9, 17, textColor);
            DrawStatusBadge(app->GetAppointmentStatus(), 1350, y+9);
            DrawDivider(y+36); y += 40; found++;
        }
    }

    if (found == 0)
        DrawText("No appointments scheduled for today.", 80, y+14, 20, subTextColor);

    DrawText("Press any key to go back", 80, 1020, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  MARK COMPLETE
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowMarkComplete(Doctor* doctor)
{
    int  id, count = 0;
    bool flag = true;

    do
    {
        flag = true;
        window.clear(bgColor);
        DrawHeader("Mark Appointment Complete");
        ShowDoctorInfoBar(doctor);

        try
        {
            id = GetIntInput("Enter Appointment ID:", 130, 250);
            doctor->ChekAppointmentByID(id);
        }
        catch (const Hospitalexception& e)
        { ShowError(e.what()); flag = false; count++; }

    } while (count < 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many failed attempts."); return false; }

    Appointment* app = doctor->GetAppointmentByID(id);
    if (ShowConfirm("Mark Appointment " + to_string(id) + " as Completed?"))
    {
        app->SetAppointmentStatus("completed");
        ShowSuccess("Appointment marked as completed.");
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  MARK NO-SHOW
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowMarkNoShow(Doctor* doctor)
{
    int  id, count = 0;
    bool flag = true;

    do
    {
        flag = true;
        window.clear(bgColor);
        DrawHeader("Mark Appointment No-Show");
        ShowDoctorInfoBar(doctor);

        try
        {
            id = GetIntInput("Enter Appointment ID:", 130, 250);
            doctor->ChekAppointmentByID(id);
        }
        catch (const Hospitalexception& e)
        { ShowError(e.what()); flag = false; count++; }

    } while (count < 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many failed attempts."); return false; }

    Appointment* app = doctor->GetAppointmentByID(id);
    if (ShowConfirm("Mark Appointment " + to_string(id) + " as No-Show?"))
    {
        app->SetAppointmentStatus("no-show");
        ShowSuccess("Appointment marked as no-show.");
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  WRITE PRESCRIPTION
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowWritePrescription(Admin* admin, Doctor* d)
{
    // ── Step 1: Appointment ID ─────────────
    int  appId = 0, count = 0;
    bool flag  = false;

    do
    {
        flag = false;
        window.clear(bgColor);
        DrawHeader("Write Prescription", "Step 1 of 3 — Select Appointment");
        ShowDoctorInfoBar(d);
        DrawRect(130, 160, 1660, 60, Color(15,35,60), 1, accentColor);
        DrawText("Enter the Appointment ID for which you want to write a prescription.",
                 150, 178, 17, subTextColor);
        window.display();

        try
        {
            appId = GetIntInput("Appointment ID:", 680, 280);
            d->ChekAppointmentByID(appId);
            flag = true;
        }
        catch (const Hospitalexception& e)
        { ShowError(e.what()); count++; }

    } while (count < 3 && !flag);

    if (!flag)
    { ShowError("Too many failed attempts. Returning to menu."); return false; }

    // ── Step 2: Medicines ──────────────────
    MyString medicines[10];
    int      medCount     = 0;
    bool     enteringMeds = true;
    string   currentInput = "";  // current medicine being typed

    while (enteringMeds && window.isOpen())
    {
        // ── Draw full screen every frame ──────
        window.clear(bgColor);
        DrawHeader("Write Prescription", "Step 2 of 3 — Add Medicines");
        ShowDoctorInfoBar(d);

        // progress bar
        DrawRect(130, 158, 1660, 8, Color(30,40,60));
        DrawRect(130, 158, (medCount / 10.f) * 1660, 8, accentColor);

        // instruction
        DrawRect(130, 175, 1660, 55, Color(15,35,60), 1, accentColor);
        DrawText("Type medicine name then press Enter to add. Click Done when finished.",
                 150, 193, 16, subTextColor);

        // medicines list header
        float listY = 240;
        DrawRect(130, listY, 1660, 36, Color(0,80,120));
        DrawText("Medicines Added (" + to_string(medCount) + "/10):",
                 150, listY+9, 17, accentColor);
        listY += 36;

        // added medicines
        for (int i = 0; i < medCount; i++)
        {
            Color rc = (i%2==0) ? Color(20,35,55) : Color(15,28,45);
            DrawRect(130, listY, 1560, 38, rc, 1, Color(40,60,90));
            DrawRect(140, listY+7, 26, 24, accentColor);
            DrawText(to_string(i+1), 146, listY+9, 14, Color(10,18,35));
            DrawText(string(medicines[i].GetString()), 178, listY+9, 17, textColor);

            // ── Delete button per medicine ──────
            Color delCol = IsMouseOver(1660, listY+6, 120, 26)
                         ? Color(200,50,50) : Color(150,35,35);
            DrawRect(1663, listY+9, 120, 26, Color(0,0,0,60));
            DrawRect(1660, listY+6, 120, 26, delCol, 1, errorColor);
            DrawText("Remove", 1668, listY+10, 13, Color::White);

            listY += 40;
        }

        // empty slots
        for (int i = medCount; i < 10 && listY < 760; i++)
        {
            DrawRect(130, listY, 1660, 38, Color(12,20,35), 1, Color(30,40,55));
            DrawText("Slot " + to_string(i+1) + " — empty",
                     178, listY+9, 16, Color(50,60,80));
            listY += 40;
        }

        // ── Input box ────────────────────────
        float inputY = 820;
        DrawRect(130, inputY, 1200, 55, Color(30,45,70), 2, accentColor);
        DrawText(currentInput + "|", 150, inputY+14, 20, textColor);
        DrawText("Medicine " + to_string(medCount+1) + ":",
                 130, inputY-26, 18, accentColor);

        // ── Add button ───────────────────────
        float addBtnX = 1350, addBtnY = inputY;
        Color addCol = (!currentInput.empty())
                     ? (IsMouseOver(addBtnX, addBtnY, 200, 55)
                        ? Color(0,180,120) : Color(0,140,90))
                     : Color(35,35,45);
        DrawRect(addBtnX+3, addBtnY+3, 200, 55, Color(0,0,0,60));
        DrawRect(addBtnX, addBtnY, 200, 55, addCol,
                 2, !currentInput.empty() ? successColor : Color(60,60,70));
        DrawText("+ Add", addBtnX+60, addBtnY+16, 18,
                 !currentInput.empty() ? Color::White : Color(70,70,80));

        // ── Done button ───────────────────────
        float doneBtnX = 1570, doneBtnY = inputY;
        Color doneCol;
        if (medCount > 0)
            doneCol = IsMouseOver(doneBtnX, doneBtnY, 220, 55)
                    ? Color(0,200,150) : Color(0,160,110);
        else
            doneCol = Color(35,35,45);

        DrawRect(doneBtnX+3, doneBtnY+3, 220, 55, Color(0,0,0,60));
        DrawRect(doneBtnX, doneBtnY, 220, 55, doneCol,
                 2, medCount > 0 ? successColor : Color(60,60,70));
        DrawText(medCount > 0 ? "Done >" : "Add 1 first",
                 doneBtnX+18, doneBtnY+16, 17,
                 medCount > 0 ? Color::White : Color(70,70,80));

        // hint
        DrawCenteredText("Enter = add medicine   |   Click Done or press F1 when finished",
                         894, 15, subTextColor);

        window.display();

        // ── Handle events ────────────────────
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            // ── Keyboard ─────────────────────
            if (event.type == Event::TextEntered)
            {
                if (event.text.unicode == 8 && !currentInput.empty())
                    currentInput.pop_back();              // backspace
                else if (event.text.unicode == 13)        // Enter — add medicine
                {
                    if (!currentInput.empty() && medCount < 10)
                    {
                        medicines[medCount] = currentInput;
                        medCount++;
                        currentInput = "";
                        if (medCount == 10) enteringMeds = false;
                    }
                    else if (currentInput.empty() && medCount > 0)
                        enteringMeds = false;             // Enter on empty = done
                }
                else if (event.text.unicode < 128)
                    currentInput += static_cast<char>(event.text.unicode);
            }

            if (event.type == Event::KeyPressed)
            {
                // F1 = done
                if (event.key.code == Keyboard::F1 && medCount > 0)
                    enteringMeds = false;

                // Escape = cancel whole function
                if (event.key.code == Keyboard::Escape)
                    return false;
            }

            // ── Mouse clicks ─────────────────
            if (event.type == Event::MouseButtonPressed)
            {
                // Add button click
                if (IsMouseOver(addBtnX, addBtnY, 200, 55) &&
                    !currentInput.empty() && medCount < 10)
                {
                    medicines[medCount] = currentInput;
                    medCount++;
                    currentInput = "";
                    if (medCount == 10) enteringMeds = false;
                }

                // Done button click
                if (IsMouseOver(doneBtnX, doneBtnY, 220, 55) && medCount > 0)
                    enteringMeds = false;

                // Remove button click — per row
                float ry = 276;
                for (int i = 0; i < medCount; i++)
                {
                    if (IsMouseOver(1660, ry+6, 120, 26))
                    {
                        // shift medicines left
                        for (int j = i; j < medCount - 1; j++)
                            medicines[j] = medicines[j+1];
                        medicines[medCount-1] = MyString("");
                        medCount--;
                        break;
                    }
                    ry += 40;
                }
            }
        }
    }

    if (medCount == 0) return false;

    // ── Step 3: Notes ─────────────────────
    string notesInput = "";
    bool   notesDone  = false;

    while (window.isOpen() && !notesDone)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::TextEntered)
            {
                if      (event.text.unicode == 8  && !notesInput.empty())
                    notesInput.pop_back();
                else if (event.text.unicode == 13)
                    notesDone = true;
                else if (event.text.unicode == 27)
                    notesDone = true;  // skip notes
                else if (event.text.unicode < 128)
                    notesInput += static_cast<char>(event.text.unicode);
            }
            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Escape)
                notesDone = true;
            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(1400, 700, 280, 55)) notesDone = true;
            }
        }

        window.clear(bgColor);
        DrawHeader("Write Prescription", "Step 3 of 3 — Doctor's Notes");
        ShowDoctorInfoBar(d);

        // medicines summary
        DrawRect(130, 158, 1660, 40, Color(0,80,120));
        DrawText("Medicines prescribed: " + to_string(medCount),
                 150, 168, 17, accentColor);

        float sumY = 205;
        for (int i = 0; i < medCount; i++)
        {
            DrawRect(130, sumY, 1660, 34,
                     (i%2==0) ? Color(20,35,55) : Color(15,28,45));
            DrawRect(140, sumY+5, 22, 22, accentColor);
            DrawText(to_string(i+1), 145, sumY+7, 13, Color(10,18,35));
            DrawText(string(medicines[i].GetString()), 173, sumY+7, 17, textColor);
            sumY += 36;
        }

        DrawDivider(sumY + 12);
        DrawRect(130, sumY+22, 1660, 55, Color(15,35,60), 1, accentColor);
        DrawText("Enter notes below. Press Enter or click Skip to continue.",
                 150, sumY+36, 16, subTextColor);

        // notes input
        DrawText("Doctor's Notes:", 130, sumY+90, 18, accentColor);
        DrawRect(130, sumY+118, 1400, 55, Color(30,45,70), 2, accentColor);
        DrawText(notesInput + "|", 150, sumY+132, 20, textColor);

        // skip button
        Color skipCol = IsMouseOver(1400, 700, 280, 55)
                      ? buttonHover : buttonColor;
        DrawButton("Skip / Done", 1400, 700, 280, 55, skipCol);

        window.display();
    }

    MyString notes = notesInput;

    // ── Step 4: Review & Confirm ──────────
    bool reviewing = true;
    while (reviewing && window.isOpen())
    {
        window.clear(bgColor);
        DrawHeader("Write Prescription", "Review & Confirm");
        ShowDoctorInfoBar(d);

        float cX = 100, cY = 160, cW = 1720;

        DrawRect(cX, cY, cW, 60, Color(15,60,100));
        DrawText("MediCore Hospital — Prescription Review",
                 cX+24, cY+16, 22, Color::White);
        DrawText("Rx", cX+cW-68, cY+10, 34, Color(255,220,100));
        cY += 60;

        DrawRect(cX, cY, cW, 50, Color(235,240,250,20));
        DrawText("Appointment ID: " + to_string(appId), cX+24, cY+14, 18, subTextColor);
        DrawText("Doctor: Dr. " + d->GetName(), cX+500, cY+14, 18, subTextColor);
        cY += 50;

        DrawRect(cX, cY, cW, 36, Color(200,220,240,30));
        DrawText("MEDICINES (" + to_string(medCount) + ")",
                 cX+24, cY+9, 17, accentColor);
        cY += 36;

        for (int i = 0; i < medCount; i++)
        {
            DrawRect(cX, cY, cW, 36,
                     (i%2==0) ? Color(15,28,45) : Color(20,35,55));
            DrawRect(cX+12, cY+7, 22, 22, accentColor);
            DrawText(to_string(i+1), cX+16, cY+9, 14, Color(10,18,35));
            DrawText(string(medicines[i].GetString()), cX+44, cY+9, 18, textColor);
            cY += 36;
        }

        cY += 6;
        DrawRect(cX, cY, cW, 36, Color(240,220,180,20));
        DrawText("NOTES", cX+24, cY+9, 17, warningColor);
        cY += 36;
        DrawRect(cX, cY, cW, 50, Color(15,28,45));
        DrawText(notes.GetSize() > 0
                 ? string(notes.GetString()) : "No notes added.",
                 cX+24, cY+12, 18,
                 notes.GetSize() > 0 ? textColor : subTextColor);
        cY += 60;

        float btnY = cY + 24;
        Color saveCol = IsMouseOver(1100, btnY, 280, 62)
                      ? Color(0,180,120) : Color(0,140,90);
        Color editCol = IsMouseOver(500, btnY, 280, 62)
                      ? buttonHover : buttonColor;
        Color cancCol = IsMouseOver(100, btnY, 220, 62)
                      ? Color(180,40,40) : Color(130,30,30);

        DrawButton("Save Prescription", 1100, btnY, 280, 62, saveCol);
        DrawButton("Edit Medicines",     500, btnY, 280, 62, editCol);
        DrawButton("Cancel",             100, btnY, 220, 62, cancCol);
        DrawCenteredText("Y = Save   N = Cancel", btnY + 78, 16, subTextColor);

        window.display();

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Y)
                {
                    admin->SavePrescription(d, appId, medicines, medCount, notes);
                    ShowSuccess("Prescription saved for Appointment ID: " +
                                to_string(appId));
                    return true;
                }
                if (event.key.code == Keyboard::N ||
                    event.key.code == Keyboard::Escape)
                    reviewing = false;
            }
            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(1100, btnY, 280, 62))
                {
                    admin->SavePrescription(d, appId, medicines, medCount, notes);
                    ShowSuccess("Prescription saved for Appointment ID: " +
                                to_string(appId));
                    return true;
                }
                else if (IsMouseOver(500, btnY, 280, 62))
                { ShowWritePrescription(admin, d); return false; }
                else if (IsMouseOver(100, btnY, 220, 62))
                    reviewing = false;
            }
        }
    }
    return false;
}

// ─────────────────────────────────────────────
//  PATIENT MEDICAL HISTORY (doctor view)
// ─────────────────────────────────────────────

void SFML_Linkage::ShowPatientMedicalHistory(Doctor* doctor,Storage<Patient>& patients)
{
    bool flag  = false;
    int  count = 0, id = 0, Pindex = -1;

    do
    {
        flag = true;
        window.clear(bgColor);
        DrawHeader("View Medical History");
        ShowDoctorInfoBar(doctor);
        window.display();

        try
        {
            id = GetIntInput("Enter Patient ID:", 680, 260);
            if (!Validator::ValidateIDinData(id, patients))
                throw Invalidinput("Patient Does Not Exist");
            Pindex = patients.GetIndex(id);
        }
        catch (const Hospitalexception& e)
        { ShowError(e.what()); count++; flag = false; }

    } while (count < 3 && !flag);

    if (!flag || Pindex == -1)
    { ShowError("Access denied. Patient not found."); return; }

    ShowMyMedicalHistory(patients[Pindex]);
}

// ─────────────────────────────────────────────
//  DOCTOR PROFILE
// ─────────────────────────────────────────────

void SFML_Linkage::ShowDoctor(Doctor* d)
{
    window.clear(bgColor);
    DrawHeader("Doctor Profile");
    DrawInfoBox("Name",             "Dr. " + d->GetName(),      70,  150);
    DrawInfoBox("Specialization",   d->GetSpecialization(),     70,  246);
    DrawInfoBox("Consultation Fee", "PKR " + to_string((int)d->GetFee()), 70, 342);
    DrawText("Press any key to go back", 70, 460, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  DOCTORS BY SPECIALIZATION
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowDoctorsBySpecialization(Storage<Doctor>& doctors,const MyString& specialization,float& y)
{
    y = 155;
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText("ID",       80,  y+9, 17, accentColor);
    DrawText("Name",    200,  y+9, 17, accentColor);
    DrawText("Contact", 800,  y+9, 17, accentColor);
    DrawText("Fee",    1300,  y+9, 17, accentColor);
    y += 36;

    int found = 0;
    for (int i = 0; i < doctors.GetSize() && y < 940; i++)
    {
        bool match = Validator::ValidateToLowerString(specialization,doctors[i]->GetSpecialization());
        if (!match) continue;

        Color rc = (found%2==0) ? Color(255,255,255,5) : Color(0,0,0,0);
        DrawRect(70, y, 1780, 34, rc);
        DrawText(to_string(doctors[i]->GetID()),      80,  y+8, 17, textColor);
        DrawText("Dr. " + doctors[i]->GetName(),     200,  y+8, 17, textColor);
        DrawText(doctors[i]->GetPhoneNo(),            800,  y+8, 17, textColor);
        DrawText(to_string((int)doctors[i]->GetFee()), 1300, y+8, 17, textColor);
        DrawDivider(y+34); y += 38; found++;
    }

    if (found == 0)
    { ShowError("No doctors found for: " + specialization); return false; }

    DrawText(to_string(found) + " doctor(s) found", 80, y+14, 18, successColor);
    DrawText("Press any key to continue", 70, 1020, 17, subTextColor);
    window.display();
    return true;
}

// ─────────────────────────────────────────────
//  SHOW DOCTOR SUMMARY
// ─────────────────────────────────────────────

void SFML_Linkage::ShowDoctorSummaryBox(Doctor* doctor)
{
    DrawRect(130, 160, 780, 90, panelColor, 1, accentColor);
    DrawText("Doctor:",         150, 170, 16, subTextColor);
    DrawText("Dr. " + doctor->GetName(), 150, 192, 22, textColor);
    DrawText(doctor->GetSpecialization(), 150, 220, 18, accentColor);

    DrawRect(930, 160, 860, 90, panelColor, 1, accentColor);
    DrawText("Consultation Fee:", 950, 170, 16, subTextColor);
    DrawText("PKR " + to_string((int)doctor->GetFee()), 950, 196, 28, successColor);
}
// ─────────────────────────────────────────────
//  ADMIN MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowAdminMenu(Admin* a)
{
    string options[] = {
        "Add Doctor",
        "Add Patient",
        "Remove Doctor",
        "View All Patients",
        "View All Doctors",
        "View All Appointments",
        "View Unpaid Bills",
        "Discharge Patient",
        "View Security Log",
        "Generate Daily Report",
        "Logout"
    };
    return ShowMenu("Admin Panel", options, 11,
                    "MediCore Administration | " + a->GetName());
}

// ─────────────────────────────────────────────
//  ADD DOCTOR
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowAddDoctor(Storage<Doctor>& doctors, Admin* a)
{
    int  count = 0;
    bool flag  = true;

    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString fname = GetTextInput("First Name:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString lname = GetTextInput("Last Name:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString spec  = GetTextInput("Specialization:", 130, 140);

    MyString contact;
    do
    {
        flag = true;
        window.clear(bgColor); DrawHeader("Add Doctor");
        contact = GetTextInput("Contact (11 digits):", 130, 140);
        try
        {
            if (!Validator::ValidateContact(contact))
                throw Invalidinput("Invalid! 11 digits only, no letters.");
        }
        catch (Hospitalexception& e)
        { ShowError(e.what()); flag = false; count++; }
    } while (count <= 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many wrong attempts."); return false; }

    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString Gender = GetTextInput("Gender:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Doctor");
    MyString Age = GetTextInput("Age:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Doctor");
    float fee = GetFloatInput("Consultation Fee (PKR):", 130, 140);

    count = 0;
    MyString pass;
    do
    {
        flag = true;
        window.clear(bgColor); DrawHeader("Add Doctor");
        pass = GetTextInput("Password (min 6 chars):", 130, 140, true);
        try
        {
            if (!Validator::ValidatePassword(pass))
                throw Invalidinput("Min 6 characters, no spaces.");
        }
        catch (Hospitalexception& e)
        { ShowError(e.what()); count++; flag = false; }
    } while (count <= 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many wrong attempts."); return false; }

    if (ShowConfirm("Add Dr. " + fname + " " + lname + " (" + spec + ")?"))
    {
        a->AddDoctors(fname, lname, stoi(Age), Gender, contact, pass, spec, fee);
        ShowSuccess("Doctor ID: " + to_string(doctors.GetMaxSize()) +
                    " added successfully.");
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  ADD PATIENT
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowAddPatient(Storage<Patient>& patients, Admin* a)
{
    int  count = 0;
    bool flag  = true;

    window.clear(bgColor); DrawHeader("Add Patient");
    MyString fname = GetTextInput("First Name:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Patient");
    MyString lname = GetTextInput("Last Name:", 130, 140);

    MyString contact;
    do
    {
        flag = true;
        window.clear(bgColor); DrawHeader("Add Patient");
        contact = GetTextInput("Contact (11 digits):", 130, 140);
        try
        {
            if (!Validator::ValidateContact(contact))
                throw Invalidinput("Invalid! 11 digits only, no letters.");
        }
        catch (Hospitalexception& e)
        { ShowError(e.what()); count++; flag = false; }
    } while (count <= 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many wrong attempts."); return false; }

    window.clear(bgColor); DrawHeader("Add Patient");
    MyString Gender = GetTextInput("Gender:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Patient");
    MyString Age = GetTextInput("Age:", 130, 140);
    window.clear(bgColor); DrawHeader("Add Patient");
    float balance = GetFloatInput("Initial Balance (PKR):", 130, 140);

    count = 0;
    MyString pass;
    do
    {
        flag = true;
        window.clear(bgColor); DrawHeader("Add Patient");
        pass = GetTextInput("Password (min 6 chars):", 130, 140, true);
        try
        {
            if (!Validator::ValidatePassword(pass))
                throw Invalidinput("Min 6 characters, no spaces.");
        }
        catch (Hospitalexception& e)
        { ShowError(e.what()); count++; flag = false; }
    } while (count <= 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many wrong attempts."); return false; }

    if (ShowConfirm("Add Patient: " + fname + " " + lname + "?"))
    {
        a->AddPatient(fname, lname, stoi(Age), Gender, contact, pass, balance);
        ShowSuccess("Patient ID: " + to_string(patients.GetMaxSize()) +
                    " added successfully.");
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  REMOVE DOCTOR
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowRemoveDoctor(Admin* admin, Storage<Doctor>& Doctors)
{
    int  Dindex = 0, count = 0, id;
    bool flag = true;

    do
    {
        flag = true;
        window.clear(bgColor); DrawHeader("Remove Doctor");

        try
        {
            id = GetIntInput("Enter Doctor ID to remove:", 130, 250);
            if (!Validator::ValidateIDinData(id, Doctors))
                throw Invalidinput("No Doctor with that ID.");
            Dindex = Doctors.GetIndex(id);
            if (Doctors[Dindex]->CheckPendingAppointments())
                throw Hospitalexception("Doctor has pending appointments!");
        }
        catch (Invalidinput& e)   { ShowError(e.what()); flag = false; count++; }
        catch (Hospitalexception& e) { ShowError(e.what()); return false; }

    } while (count < 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many wrong attempts."); return false; }

    if (ShowConfirm("Remove Doctor ID: " + to_string(id) + "? Cannot be undone."))
    {
        admin->RemoveDoctor(id);
        ShowSuccess("Doctor removed successfully.");
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  DISCHARGE PATIENT
// ─────────────────────────────────────────────

int SFML_Linkage::ShowDischargePatient(Storage<Patient>& Patients)
{
    int  Pindex = 0, count = 0, id;
    bool flag = true;

    do
    {
        flag = true;
        window.clear(bgColor); DrawHeader("Discharge Patient");

        try
        {
            id = GetIntInput("Enter Patient ID to Discharge:", 130, 250);
            if (!Validator::ValidateIDinData(id, Patients))
                throw Invalidinput("No Patient with that ID.");
            Pindex = Patients.GetIndex(id);
            if (Patients[Pindex]->CheckUnpaidBills())
                throw Hospitalexception("Patient has unpaid bills!");
        }
        catch (Invalidinput& e)   { ShowError(e.what()); count++; flag = false; }
        catch (Hospitalexception& e) { ShowError(e.what()); return 0; }

    } while (count < 3 && !flag);

    if (count >= 3 && !flag)
    { ShowError("Too many wrong attempts."); return 0; }

    if (ShowConfirm("Discharge Patient ID: " + to_string(id) + "? Cannot be undone."))
        return id;

    return 0;
}

// ─────────────────────────────────────────────
//  ROW RENDERERS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowPatient(Patient* p, float& y)
{
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText(to_string(p->GetID()),                    80,  y+9, 17, textColor);
    DrawText(p->GetFirstName() + " " + p->GetLastName(), 220, y+9, 17, textColor);
    DrawText(to_string(p->GetAge()),                   600, y+9, 17, textColor);
    DrawText(p->GetGender(),                           740, y+9, 17, textColor);
    DrawText(p->GetPhoneNo(),                          900, y+9, 17, textColor);
    DrawText("PKR " + to_string((int)p->GetBalance()),1300, y+9, 17, textColor);
    DrawDivider(y+36);
    y += 40;
}

void SFML_Linkage::ShowDoctor(Doctor* doctor, float& y)
{
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText(to_string(doctor->GetID()),          80,  y+9, 17, accentColor);
    DrawText(doctor->GetName(),                  220,  y+9, 17, accentColor);
    DrawText(doctor->GetSpecialization(),        660,  y+9, 17, accentColor);
    DrawText(doctor->GetPhoneNo(),              1060,  y+9, 17, accentColor);
    DrawText(to_string((int)doctor->GetFee()),  1500,  y+9, 17, accentColor);
    y += 40;
}

void SFML_Linkage::ShowAppointment(Appointment* a, float& y)
{
    DrawRect(70, y, 1780, 36, Color(255,255,255,5));
    DrawText(to_string(a->GetID()),             80,  y+9, 17, textColor);
    DrawText(a->GetPatient()->GetName(),       220,  y+9, 17, textColor);
    DrawText("Dr. " + a->GetDoctor()->GetName(), 620, y+9, 17, textColor);
    DrawText(a->GetDate().GetString(),         1020, y+9, 17, textColor);
    DrawText(a->GetTime().GetString(),         1260, y+9, 17, textColor);
    DrawStatusBadge(a->GetAppointmentStatus(), 1500, y+9);
}

void SFML_Linkage::ShowBill(Bill* b, float& y)
{
    DrawRect(70, y, 1780, 36, Color(255,255,255,5));
    DrawText(to_string(b->GetID()),                   80,  y+9, 17, textColor);
    DrawText(b->GetPatient()->GetName(),             250,  y+9, 17, textColor);
    DrawText("PKR " + to_string((int)b->GetAmount()), 700, y+9, 17, textColor);
    DrawStatusBadge(b->GetPaymentStatus(),           1000, y+9);
    DrawText(b->GetDate().GetString(),               1300, y+9, 17, textColor);
}

// ─────────────────────────────────────────────
//  ALL PATIENTS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowAllPatient(Storage<Patient>& patients)
{
    window.clear(bgColor);
    DrawHeader("All Patients");

    float y = 140;
    DrawRect(70, y, 1780, 36, Color(0,80,120));
    DrawText("ID",       80,  y+9, 17, accentColor);
    DrawText("Name",    220,  y+9, 17, accentColor);
    DrawText("Age",     600,  y+9, 17, accentColor);
    DrawText("Gender",  740,  y+9, 17, accentColor);
    DrawText("Contact", 900,  y+9, 17, accentColor);
    DrawText("Balance",1300,  y+9, 17, accentColor);
    y += 36;

    if (patients.GetSize() == 0)
        DrawText("No patients found.", 80, y+14, 20, subTextColor);
    else
        for (int i = 0; i < patients.GetSize() && y < 960; i++)
            ShowPatient(patients[i], y);

    DrawText("Press any key to go back", 80, 1020, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  ALL DOCTORS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowAllDoctor(Storage<Doctor>& doctors)
{
    window.clear(bgColor);
    DrawHeader("All Doctors");

    float y = 140;
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText("ID",              80,  y+9, 17, accentColor);
    DrawText("Name",           220,  y+9, 17, accentColor);
    DrawText("Specialization", 660,  y+9, 17, accentColor);
    DrawText("Contact",       1060,  y+9, 17, accentColor);
    DrawText("Fee (PKR)",     1500,  y+9, 17, accentColor);
    y += 36;

    if (doctors.GetSize() == 0)
        DrawText("No doctors found.", 80, y+14, 20, subTextColor);
    else
    {
        for (int i = 0; i < doctors.GetSize() && y < 960; i++)
        {
            ShowDoctor(doctors[i], y);
            DrawDivider(y + 4);
        }
        DrawText("Total: " + to_string(doctors.GetSize()),
                 80, y+14, 18, successColor);
    }

    DrawText("Press any key to go back", 80, 1020, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  ALL APPOINTMENTS
// ─────────────────────────────────────────────

void SFML_Linkage::ShowAllAppointments(Storage<Appointment>& appointments)
{
    window.clear(bgColor);
    DrawHeader("All Appointments");

    float y = 140;
    DrawRect(70, y, 1780, 36, panelColor);
    DrawText("ID",       80,  y+9, 17, accentColor);
    DrawText("Patient", 220,  y+9, 17, accentColor);
    DrawText("Doctor",  620,  y+9, 17, accentColor);
    DrawText("Date",   1020,  y+9, 17, accentColor);
    DrawText("Time",   1260,  y+9, 17, accentColor);
    DrawText("Status", 1500,  y+9, 17, accentColor);
    y += 36;

    for (int i = 0; i < appointments.GetSize() && y < 960; i++)
    {
        if (appointments[i] != nullptr)
        { ShowAppointment(appointments[i], y); DrawDivider(y+4); y += 40; }
    }

    DrawText("Total: " + to_string(appointments.GetSize()),
             80, y+14, 18, successColor);
    DrawText("Press any key to go back", 80, 1020, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  UNPAID BILLS
// ─────────────────────────────────────────────

bool SFML_Linkage::ShowUnpaidBills(Storage<Bill>& bills)
{
    window.clear(bgColor);
    DrawHeader("Unpaid Bills");

    float y = 140;
    int   found = 0;

    DrawRect(70, y, 1780, 36, panelColor);
    DrawText("Bill ID",  80,  y+9, 17, accentColor);
    DrawText("Patient", 250,  y+9, 17, accentColor);
    DrawText("Amount",  700,  y+9, 17, accentColor);
    DrawText("Status", 1000,  y+9, 17, accentColor);
    DrawText("Date",   1300,  y+9, 17, accentColor);
    y += 36;

    for (int i = 0; i < bills.GetSize() && y < 960; i++)
    {
        if (bills[i] != nullptr &&
            Validator::ValidateToLowerString("unpaid", bills[i]->GetPaymentStatus()))
        {
            ShowBill(bills[i], y);
            DrawDivider(y+4); y += 40; found++;
        }
    }

    if (found == 0)
        DrawText("No unpaid bills found.", 80, y+14, 20, subTextColor);

    DrawText("Total unpaid: " + to_string(found), 80, y+14, 18, successColor);
    DrawText("Press any key to go back", 80, 1020, 18, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
    return found > 0;
}

// ─────────────────────────────────────────────
//  SECURITY LOG
// ─────────────────────────────────────────────

void SFML_Linkage::ShowSecurityLog(Storage<SecurityLog>& SecuityBreach)
{
    window.clear(bgColor);
    DrawHeader("Security Log");

    float y = 140;

    if (SecuityBreach.GetSize() == 0)
    {
        DrawText("No security events logged.", 80, y+14, 20, subTextColor);
    }
    else
    {
        DrawRect(70, y, 1780, 36, panelColor);
        DrawText("Log ID",    80,  y+9, 17, accentColor);
        DrawText("User ID",  220,  y+9, 17, accentColor);
        DrawText("Type",     420,  y+9, 17, accentColor);
        DrawText("Time",     680,  y+9, 17, accentColor);
        DrawText("Date",     900,  y+9, 17, accentColor);
        DrawText("Status",  1100,  y+9, 17, accentColor);
        y += 36;

        for (int i = 0; i < SecuityBreach.GetSize() && y < 960; i++)
        {
            if (SecuityBreach[i] == nullptr) continue;

            Color rc = (i%2==0) ? Color(255,255,255,5) : Color(0,0,0,0);
            DrawRect(70, y, 1780, 34, rc);

            DrawText(to_string(SecuityBreach[i]->GetID()),     80,  y+8, 17, textColor);
            DrawText(to_string(SecuityBreach[i]->GetUserID()),   220,  y+8, 17, textColor);
            DrawText(string(SecuityBreach[i]->GetUserType().GetString()), 420, y+8, 17, textColor);
            DrawText(string(SecuityBreach[i]->GetTime().GetString()),     680, y+8, 17, textColor);
            DrawText(string(SecuityBreach[i]->GetDate().GetString()),     900, y+8, 17, textColor);

            string status = string(SecuityBreach[i]->GetStatus().GetString());
            Color  sCol   = (status == "Failed Login Attempt") ? errorColor : warningColor;
            DrawText(status, 1100, y+8, 17, sCol);

            DrawDivider(y+34); y += 38;
        }
    }

    DrawText("Total records: " + to_string(SecuityBreach.GetSize()),
             80, y+14, 18, successColor);
    DrawText("Press any key to go back", 80, 1020, 17, subTextColor);
    window.display();

    bool done = false;
    while (window.isOpen() && !done)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)             window.close();
            if (e.type == Event::KeyPressed)         done = true;
            if (e.type == Event::MouseButtonPressed) done = true;
        }
    }
}

// ─────────────────────────────────────────────
//  DAILY REPORT  (3-tab layout)
// ─────────────────────────────────────────────

void SFML_Linkage::ShowDailyReport(Admin* a)
{
    Day   today          = Day::GetTodayDate();
    int   totalToday     = a->GetTotalAppointmentsToday();
    int   pendingToday   = a->GetAppointmentCountByStatus("pending");
    int   completedToday = a->GetAppointmentCountByStatus("completed");
    int   noShowToday    = a->GetAppointmentCountByStatus("no-show");
    int   cancelledToday = a->GetAppointmentCountByStatus("cancelled");
    float revenueToday   = a->GetTodayRevenue();
    int   unpaidCount    = a->GetUnpaidBillsCount();
    int   secBreaches    = a->GetTotalSecurityBreaches();

    int  page    = 0;
    bool viewing = true;

    while (viewing && window.isOpen())
    {
        window.clear(bgColor);
        DrawHeader("Daily Report", "Date: " + today.GetString());

        // ── Tab bar ─────────────────────────────
        float tabY = 95, tabW = 400;
        string tabs[] = {"Overview", "Unpaid Bills", "Doctor Summary"};
        for (int i = 0; i < 3; i++)
        {
            float tabX = 160 + i * (tabW + 14);
            Color tabCol  = (page == i) ? accentColor   : Color(30, 45, 70);
            Color textCol = (page == i) ? Color(10,18,35): subTextColor;
            DrawRect(tabX, tabY, tabW, 40, tabCol, 1,
                     page==i ? accentColor : Color(50,70,100));
            Text t; t.setFont(font);
            t.setString(to_string(i+1) + ". " + tabs[i]);
            t.setCharacterSize(19); t.setFillColor(textCol);
            float tx = tabX + (tabW - t.getLocalBounds().width) / 2;
            t.setPosition(tx, tabY+9); window.draw(t);
        }
        DrawRect(0, 135, 1920, 2, accentColor);

        // ════════════ PAGE 0 — OVERVIEW ═════════
        if (page == 0)
        {
            float y = 155;

            DrawRect(80, y, 1760, 42, Color(0,80,120));
            DrawText("APPOINTMENTS TODAY", 100, y+11, 18, Color::White);
            y += 42;

            DrawRect(80, y, 1760, 72, panelColor, 1, accentColor);
            DrawText("Total", 100, y+10, 16, subTextColor);
            DrawText(to_string(totalToday), 100, y+32, 32, textColor);

            float bW = 415, bY = y + 82;
            // pending
            DrawRect(80,          bY, bW, 84, panelColor, 1, warningColor);
            DrawText("Pending",   100, bY+10, 16, subTextColor);
            DrawText(to_string(pendingToday), 100, bY+32, 30, warningColor);
            // completed
            DrawRect(80+bW+14,    bY, bW, 84, panelColor, 1, successColor);
            DrawText("Completed", 100+bW+14, bY+10, 16, subTextColor);
            DrawText(to_string(completedToday), 100+bW+14, bY+32, 30, successColor);
            // no-show
            DrawRect(80+(bW+14)*2, bY, bW, 84, panelColor, 1, Color(180,80,0));
            DrawText("No-Show", 100+(bW+14)*2, bY+10, 16, subTextColor);
            DrawText(to_string(noShowToday), 100+(bW+14)*2, bY+32, 30, Color(220,120,0));
            // cancelled
            DrawRect(80+(bW+14)*3, bY, bW, 84, panelColor, 1, errorColor);
            DrawText("Cancelled", 100+(bW+14)*3, bY+10, 16, subTextColor);
            DrawText(to_string(cancelledToday), 100+(bW+14)*3, bY+32, 30, errorColor);

            y = bY + 104;
            DrawDivider(y); y += 18;

            DrawRect(80, y, 1760, 42, Color(0,100,60));
            DrawText("REVENUE & BILLING", 100, y+11, 18, Color::White);
            y += 42;

            DrawRect(80,   y, 550, 84, panelColor, 1, successColor);
            DrawText("Revenue Today", 100, y+10, 16, subTextColor);
            DrawText("PKR " + to_string((int)revenueToday), 100, y+36, 28, successColor);

            DrawRect(660,  y, 550, 84, panelColor, 1, errorColor);
            DrawText("Unpaid Bills", 680, y+10, 16, subTextColor);
            DrawText(to_string(unpaidCount), 680, y+36, 28, errorColor);

            DrawRect(1240, y, 600, 84, panelColor, 1, warningColor);
            DrawText("Security Breaches", 1260, y+10, 16, subTextColor);
            DrawText(to_string(secBreaches), 1260, y+36, 28, warningColor);

            y += 104;
            DrawDivider(y); y += 18;

            DrawRect(80, y, 1760, 42, Color(20,60,100));
            DrawText("COMPLETION RATE", 100, y+11, 18, Color::White); y += 42;

            DrawRect(80, y, 1760, 62, panelColor);
            DrawText("Today's Completion:", 100, y+20, 17, subTextColor);

            float pct = totalToday > 0 ? (completedToday * 100.f / totalToday) : 0;
            DrawRect(340, y+24, 1100, 18, Color(30,40,60));
            DrawRect(340, y+24, (pct/100.f)*1100, 18, successColor);
            DrawText(to_string((int)pct) + "%", 1460, y+18, 18,
                     pct >= 70 ? successColor : warningColor);
        }

        // ════════════ PAGE 1 — UNPAID ═══════════
        else if (page == 1)
        {
            float y = 155;
            DrawRect(80, y, 1760, 42, Color(120,40,0));
            DrawText("PATIENTS WITH OUTSTANDING UNPAID BILLS", 100, y+11, 18, Color::White);
            y += 42;

            DrawRect(80, y, 1760, 36, Color(30,45,70));
            DrawText("Patient Name",  100, y+9, 17, accentColor);
            DrawText("Patient ID",    600, y+9, 17, accentColor);
            DrawText("Total Owed",    950, y+9, 17, accentColor);
            DrawText("Bills Count",  1400, y+9, 17, accentColor);
            y += 36;

            Storage<Patient>* up = a->GetPatientsWithUnpaidBills();

            if (up == nullptr || up->GetSize() == 0)
            {
                DrawRect(80, y, 1760, 74, panelColor, 1, successColor);
                DrawCenteredText("No patients with outstanding bills!", y+24, 20, successColor);
            }
            else
            {
                float totalOwed = 0;
                for (int i = 0; i < up->GetSize() && y < 940; i++)
                {
                    Patient* p    = (*up)[i];
                    float    owed = a->GetPatientTotalOwed(p);
                    int      bc   = a->GetPatientUnpaidBillsCount(p);
                    totalOwed += owed;

                    Color rc = (i%2==0) ? Color(20,32,55) : Color(15,25,44);
                    DrawRect(80, y, 1760, 40, rc, 1, Color(40,60,90));
                    DrawText(p->GetName(),                    100, y+10, 17, textColor);
                    DrawText(to_string(p->GetID()),           600, y+10, 17, textColor);
                    DrawText("PKR " + to_string((int)owed),  950, y+10, 17, errorColor);
                    DrawText(to_string(bc) + " bill(s)",    1400, y+10, 17, warningColor);
                    y += 40;
                }
                DrawDivider(y); y += 10;
                DrawRect(80, y, 1760, 44, Color(80,20,20));
                DrawText("Total Outstanding:", 100, y+12, 17, subTextColor);
                DrawText("PKR " + to_string((int)totalOwed), 480, y+12, 18, errorColor);
            }
            delete up;
        }

        // ════════════ PAGE 2 — DOCTOR SUMMARY ═══
        else if (page == 2)
        {
            float y = 155;
            DrawRect(80, y, 1760, 42, Color(0,60,100));
            DrawText("DOCTOR-WISE SUMMARY FOR TODAY", 100, y+11, 18, Color::White);
            y += 42;

            DrawRect(80, y, 1760, 36, Color(30,45,70));
            DrawText("Doctor Name",  100, y+9, 17, accentColor);
            DrawText("Completed",    700, y+9, 17, accentColor);
            DrawText("Pending",      960, y+9, 17, accentColor);
            DrawText("No-Show",     1220, y+9, 17, accentColor);
            DrawText("Total",       1480, y+9, 17, accentColor);
            y += 36;

            Storage<Doctor>* docs = a->GetDoctors();
            bool any = false;

            for (int i = 0; i < docs->GetSize() && y < 940; i++)
            {
                Doctor* doc = (*docs)[i];
                int dc = a->GetDoctorAppointmentCount(doc, "completed");
                int dp = a->GetDoctorAppointmentCount(doc, "pending");
                int dn = a->GetDoctorAppointmentCount(doc, "no-show");
                int dt = dc + dp + dn;
                if (dt == 0) continue;
                any = true;

                Color rc = (i%2==0) ? Color(20,32,55) : Color(15,25,44);
                DrawRect(80, y, 1760, 44, rc, 1, Color(40,60,90));
                DrawText("Dr. " + doc->GetName(),  100, y+12, 17, textColor);
                DrawText(to_string(dc),             700, y+12, 17, successColor);
                DrawText(to_string(dp),             960, y+12, 17, warningColor);
                DrawText(to_string(dn),            1220, y+12, 17, Color(220,120,0));
                DrawText(to_string(dt),            1480, y+12, 17, accentColor);

                if (dt > 0)
                {
                    float bw = 280.f * dc / dt;
                    DrawRect(100, y+36, 280, 6, Color(30,40,60));
                    DrawRect(100, y+36, bw,  6, successColor);
                }
                y += 50;
            }

            if (!any)
            {
                DrawRect(80, y, 1760, 74, panelColor, 1, subTextColor);
                DrawCenteredText("No appointments scheduled for today.", y+24, 20, subTextColor);
            }
        }

        // ── Navigation ───────────────────────────
        float navY = 970;

        if (page > 0)
        {
            Color c = IsMouseOver(80, navY, 200, 50) ? buttonHover : buttonColor;
            DrawButton("< " + string(page==1 ? "Overview" : "Unpaid"),
                       80, navY, 200, 50, c);
        }
        if (page < 2)
        {
            Color c = IsMouseOver(1640, navY, 200, 50) ? buttonHover : buttonColor;
            DrawButton(string(page==0 ? "Unpaid" : "Doctor Summary") + " >",
                       1640, navY, 200, 50, c);
        }

        Color bc = IsMouseOver(840, navY, 240, 50) ? Color(180,40,40) : Color(130,30,30);
        DrawButton("Back to Menu", 840, navY, 240, 50, bc);
        DrawCenteredText("Press 1-3 to switch tabs  |  Esc = back",
                         1032, 15, subTextColor);
        window.display();

        // ── Events ───────────────────────────────
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape) viewing = false;
                if (event.key.code == Keyboard::Num1)   page = 0;
                if (event.key.code == Keyboard::Num2)   page = 1;
                if (event.key.code == Keyboard::Num3)   page = 2;
            }
            if (event.type == Event::TextEntered)
            {
                if (event.text.unicode == 49) page = 0;
                if (event.text.unicode == 50) page = 1;
                if (event.text.unicode == 51) page = 2;
            }
            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(840, navY, 240, 50))  viewing = false;
                if (page > 0 && IsMouseOver(80,  navY, 200, 50)) page--;
                if (page < 2 && IsMouseOver(1640, navY, 200, 50)) page++;
                for (int i = 0; i < 3; i++)
                {
                    float tx = 160 + i * 414;
                    if (IsMouseOver(tx, 95, 400, 40)) page = i;
                }
            }
        }
    }
}