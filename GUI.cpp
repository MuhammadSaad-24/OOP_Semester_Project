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
//  The whole UI is designed against a fixed logical canvas of
//  1200 x 800 (every DrawRect/DrawText/DrawButton call in this
//  file still uses those coordinates - nothing below needed to
//  change). At startup we detect the real screen resolution,
//  size the actual OS window to fit comfortably on that screen
//  while keeping the 1200:800 aspect ratio (so nothing stretches
//  or distorts), and then attach an sf::View that maps our fixed
//  1200x800 logical space onto however big/small that window is.
//  SFML handles all the scaling for us automatically from there.

SFML_Linkage::SFML_Linkage()
{
    const float designW = 1200.f;
    const float designH = 800.f;

    VideoMode desktop = VideoMode::getDesktopMode();

    // How much would we need to shrink (or grow) the 1200x800
    // design canvas to fit inside the actual screen?
    float scaleX = desktop.width  / designW;
    float scaleY = desktop.height / designH;
    float scale  = std::min(scaleX, scaleY);

    // Leave a margin so the window doesn't butt up against the
    // edges of the screen / taskbar / dock.
    scale *= 0.9f;

    // Don't upscale past the original design size on big screens,
    // and don't let it collapse to something unusably tiny either.
    if (scale > 1.f)   scale = 1.f;
    if (scale < 0.5f)  scale = 0.5f;

    unsigned int winW = static_cast<unsigned int>(designW * scale);
    unsigned int winH = static_cast<unsigned int>(designH * scale);

    window.create(VideoMode(winW, winH), "MediCore Hospital Management System");
    window.setFramerateLimit(60);

    // Lock the drawable coordinate space to 1200x800 regardless of
    // the real window size - every existing Draw* call keeps working
    // unchanged, SFML just scales it to fit.
    window.setView(View(FloatRect(0.f, 0.f, designW, designH)));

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
    // Mouse::getPosition gives us real window pixel coordinates, but
    // our layout is expressed in the fixed 1200x800 logical space (see
    // the View set up in the constructor). mapPixelToCoords converts
    // the real pixel position into that logical space so hit-testing
    // still lines up correctly no matter what size the window actually
    // rendered at on the user's screen.
    Vector2i pixelPos = Mouse::getPosition(window);
    Vector2f mouse     = window.mapPixelToCoords(pixelPos);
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

    DrawText(status, x, y + 4, 15, col);
}

void SFML_Linkage::DrawInfoBox(const string& label, const string& value, float x, float y)
{
    DrawRect(x, y, 340, 60, panelColor, 1, Color(255,255,255,20));
    DrawText(label, x + 12, y + 8,  14, subTextColor);
    DrawText(value, x + 12, y + 30, 20, textColor);
}

// ─────────────────────────────────────────────
//  COLOR Getters
// ─────────────────────────────────────────────

Color SFML_Linkage::GetAccentColor()
{
    return accentColor;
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
    
    int num = atoi(input.c_str());
    
    if (!Validator::ValidatePositiveNumber(num))
        throw Invalidinput("ID Should be Positive Number");

    return num;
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

//_______________________________________________________
//
//_______________________________________________________

Day SFML_Linkage::ShowGettingDay()
{
    int mon,dat,year;

    DrawText("Enter Date DD/MM/YYYY : ", 100, 150, 20, accentColor);

    dat = GetIntInput("Date : ", 160, 210);
    mon = GetIntInput("Month : ", 280, 210);
    year = GetIntInput("Year : ", 400, 210);

    Day date = Day(dat,mon,year);

    if(!Validator::ValidateDate(date))
    {
        throw Invalidinput("Invalid Date! Use Format : DD-MM-YYYY "); 
    }

    return date;
}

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
    

    // get password with validation
    do
    {
        window.clear(bgColor);
        DrawHeader(role + " Login", "Enter your credentials");
        DrawText("ID: " + to_string(outID), 350, 240, 20, accentColor);
        window.display();

        outPassword = GetTextInput("Enter Password:", 350, 300, true);
        
        try
        {
            if (!Validator::ValidatePassword(outPassword))
                throw Invalidinput("Invalid password. Minimum 6 characters required.");
            else
                break;  // password valid — exit loop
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

void SFML_Linkage::ShowPatientInfoBar(Patient* p)
{
    // info bar beneath header
    DrawRect(0, 70, 1200, 40, Color(10, 40, 30));
    
    // patient ID
    DrawText("ID: " + to_string(p->GetID()), 20, 78, 16, subTextColor);
    
    // patient name
    DrawText("Patient: " + p->GetName(), 150, 78, 16, textColor);
    
    // balance
    float balance = p->GetBalance();
    Color balCol = balance > 0 ? successColor : errorColor;
    DrawText("Balance: PKR " + to_string((int)balance), 900, 78, 16, balCol);
    
    // divider line
    DrawRect(0, 110, 1200, 1, accentColor);
}

TimeSlot SFML_Linkage::ShowAvailableSlotsofDay(Storage<TimeSlot>* availableSlots, const MyString& doctorName,Day& date)
{
    const char* slotLabels[] = {
        "09:00 AM", "10:00 AM", "11:00 AM", "12:00 PM",
        "01:00 PM", "02:00 PM", "03:00 PM", "04:00 PM"
    };
    const int slotHours[]   = { 9, 10, 11, 12, 13, 14, 15, 16 };
    const int slotMinutes[] = { 0,  0,  0,  0,  0,  0,  0,  0 };
    const int totalSlots    = 8;

    int  selected  = -1;
    bool confirmed = false;

    float startX = 100;
    float startY = 180;
    float slotW  = 230;
    float slotH  = 90;
    float gapX   = 25;
    float gapY   = 20;
    int   perRow = 4;

    while (window.isOpen() && !confirmed)
    {
        window.clear(bgColor);

        DrawHeader("Select Time Slot", "Dr. " + doctorName + "  |  " + date.GetString());
        DrawCenteredText("Click on an available slot to book your appointment", 95, 15, subTextColor);

        DrawRect(0, 112, 1200, 35, Color(15, 35, 60));
        DrawText("Available Slots: " + to_string(availableSlots->GetSize()) + " / 8", 30, 120, 15, successColor);
        DrawText("Grey slots are already booked", 900, 120, 14, subTextColor);

        // ── Draw all 8 slots ─────────────────────
        for (int i = 0; i < totalSlots; i++)
        {
            int   row = i / perRow;
            int   col = i % perRow;
            float x   = startX + col * (slotW + gapX);
            float y   = startY + row * (slotH + gapY);

            // check availability
            bool available = false;
            for (int j = 0; j < availableSlots->GetSize(); j++)
            {
                if ((*availableSlots)[j]->GetHours()   == slotHours[i] &&
                    (*availableSlots)[j]->GetMinutes() == slotMinutes[i])
                {
                    available = true;
                    break;
                }
            }

            bool isHovered  = IsMouseOver(x, y, slotW, slotH) && available;
            bool isSelected = (selected == i);

            // colors based on state
            Color cardBg, cardBorder, timeCol, labelCol;

            if (!available)
            {
                cardBg     = Color(30, 30, 40);
                cardBorder = Color(60, 60, 70);
                timeCol    = Color(70, 70, 80);
                labelCol   = Color(70, 70, 80);
            }
            else if (isSelected)
            {
                cardBg     = Color(0, 80, 60);
                cardBorder = successColor;
                timeCol    = Color::White;
                labelCol   = successColor;
            }
            else if (isHovered)
            {
                cardBg     = Color(0, 60, 100);
                cardBorder = accentColor;
                timeCol    = Color(220, 240, 255);
                labelCol   = accentColor;
            }
            else
            {
                cardBg     = panelColor;
                cardBorder = Color(60, 100, 140);
                timeCol    = textColor;
                labelCol   = subTextColor;
            }

            // shadow
            DrawRect(x + 3, y + 3, slotW, slotH, Color(0, 0, 0, 60));
            // card
            DrawRect(x, y, slotW, slotH, cardBg, 2, cardBorder);
            // clock icon background
            DrawRect(x + 10, y + 10, 35, 35, Color(cardBorder.r, cardBorder.g, cardBorder.b, 60));
            DrawText("O", x + 18, y + 14, 16, cardBorder);  // clock placeholder
            // time text
            DrawText(string(slotLabels[i]), x + 55, y + 12, 22, timeCol);
            // duration
            DrawText("60 min", x + slotW - 65, y + 62, 12, labelCol);

            // status badge
            if (!available)
            {
                DrawRect(x + 10, y + 55, 90, 22, Color(80, 30, 30, 120), 1, Color(150, 50, 50));
                DrawText("BOOKED", x + 18, y + 59, 13, Color(200, 80, 80));
            }
            else if (isSelected)
            {
                DrawRect(x + 10, y + 55, 115, 22, Color(0, 100, 70, 150), 1, successColor);
                DrawText("SELECTED  v", x + 15, y + 59, 13, successColor);
            }
            else
            {
                DrawRect(x + 10, y + 55, 100, 22, Color(0, 60, 40, 100), 1, Color(0, 150, 100));
                DrawText("AVAILABLE", x + 18, y + 59, 13, Color(0, 180, 120));
            }
        }

        // ── Confirm button ───────────────────────
        float confirmX = 430;
        float confirmY = 420;
        float confirmW = 340;
        float confirmH = 55;

        if (selected != -1)
        {
            // active confirm button
            Color btnCol = IsMouseOver(confirmX, confirmY, confirmW, confirmH)
                         ? Color(0, 180, 120) : Color(0, 140, 90);
            DrawRect(confirmX + 3, confirmY + 3, confirmW, confirmH, Color(0,0,0,60));
            DrawRect(confirmX, confirmY, confirmW, confirmH, btnCol, 2, successColor);

            string confirmLabel = "Confirm " + string(slotLabels[selected]);
            Text t;
            t.setFont(font);
            t.setString(confirmLabel);
            t.setCharacterSize(20);
            t.setFillColor(Color::White);
            float tx = confirmX + (confirmW - t.getLocalBounds().width) / 2;
            t.setPosition(tx, confirmY + 16);
            window.draw(t);
        }
        else
        {
            // disabled confirm button — must select first
            DrawRect(confirmX, confirmY, confirmW, confirmH, Color(35, 35, 45), 1, Color(60, 60, 70));
            DrawCenteredText("Please select a time slot first", confirmY + 18, 17, Color(80, 80, 90));
        }

        // ── hint ─────────────────────────────────
        DrawCenteredText("You must select an available slot to continue", 490, 14, subTextColor);

        window.display();

        // ── Events ───────────────────────────────
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            // Enter to confirm
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Return && selected != -1)
                    confirmed = true;
            }

            if (event.type == Event::MouseButtonPressed)
            {
                // confirm button
                if (selected != -1 && IsMouseOver(confirmX, confirmY, confirmW, confirmH))
                {
                    confirmed = true;
                    break;
                }

                // slot click
                for (int i = 0; i < totalSlots; i++)
                {
                    int   row = i / perRow;
                    int   col = i % perRow;
                    float x   = startX + col * (slotW + gapX);
                    float y   = startY + row * (slotH + gapY);

                    if (IsMouseOver(x, y, slotW, slotH))
                    {
                        // check available
                        bool available = false;
                        for (int j = 0; j < availableSlots->GetSize(); j++)
                        {
                            if ((*availableSlots)[j]->GetHours()   == slotHours[i] &&
                                (*availableSlots)[j]->GetMinutes() == slotMinutes[i])
                            {
                                available = true;
                                break;
                            }
                        }

                        if (available)
                        {
                            // toggle selection
                            selected = (selected == i) ? -1 : i;
                        }
                        // booked slot — do nothing, no error shown
                        // cursor stays and user must pick available slot
                    }
                }
            }
        }
    }

    // guaranteed valid slot — only returns when confirmed
    return TimeSlot(slotHours[selected], slotMinutes[selected]);
}

bool SFML_Linkage::ShowBookAppointment(Patient* patient,Doctor* doctor,TimeSlot& time,Day& date)
{
    int count = 0;
    bool flag = 1;
    Storage<TimeSlot>* availableSlots = nullptr;
    
    do
    {
        flag = 1;
        window.clear(bgColor);
        DrawHeader("Book Appointment with Dr. " + doctor->GetName());
        ShowPatientInfoBar(patient);
        DrawInfoBox("Doctor Fee : ",to_string(int(doctor->GetFee())),500,120);
        
        try
        {
            date = ShowGettingDay();      
        }
        catch(Hospitalexception& e)
        {
            ShowError(e.what());
            flag = 0;
            count++;
        }
        
        
    }while(count < 3 && !flag);
        
    if (count >= 3 && !flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        return 0;
    }
    
    availableSlots = doctor->GetAvailableSlotsofDay(date);
                
    count = 0;
    do
    {
        flag = 1;
        float y = 110;
        window.clear(bgColor);
        DrawHeader("Book Appointment with Dr. " + doctor->GetName(),"Choose from Available Slots");
        ShowPatientInfoBar(patient);
        DrawInfoBox("Doctor Fee : ",to_string(int(doctor->GetFee())),500,120);

        
        try
        {

            time = ShowAvailableSlotsofDay(availableSlots,doctor->GetLastName(),date);

            if (doctor->IsSlotBooked(time,date))
                throw SlotUnavailable(time,date);
                
            if(patient->GetBalance() < doctor->GetFee())
                throw Insufficientfunds(patient->GetBalance(), doctor->GetFee());
            
    
        }
        catch(Hospitalexception& e)
        {
            ShowError(e.what());
            flag = 0;
            count++;

        }
                
    }while(count < 3 && !flag);

    if (count >= 3 && !flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        delete availableSlots;
        availableSlots = nullptr;
        return 0;
    }

    delete availableSlots;
    availableSlots = nullptr;

    return ShowConfirm("Confirm Appointment with Doctor " + doctor->GetLastName());
    // validation and booking logic is called from Patient/Admin
    // GUI just collects input and displays results
}

void SFML_Linkage::ShowCancelAppointment(Patient* p)
{
    int count = 0,id,Aindex;
    bool flag = true;

    window.clear(bgColor);
    DrawHeader("Cancel Appointment");
    ShowPatientInfoBar(p);

    Storage<Appointment>* appointments = p->GetMyAppointments();
    bool hasPending = ShowPatientsPendingAppointments(appointments);

    if (!hasPending)
    {
        return;
    }

    do
    {
        flag = true;
        try
        {
            id = GetIntInput("Enter Appointment ID to cancel:", 100, 400);

            if(!Validator::ValidateIDinData(id,*appointments));
                throw Invalidinput("Appointment Does not Exist");

            Aindex = appointments->GetIndex(id);
            
            if(!Validator::ValidateToLowerString("pending",(*appointments)[Aindex]->GetAppointmentStatus()))
                throw Invalidinput("Appointment is Not Pending");
        }
        catch(Hospitalexception& e)
        {
            ShowError(e.what());
            return;
        }
    }while(count < 3 && !flag);
    
    if (ShowConfirm("Cancel appointment ID: " + to_string(id) + "?"))
    {
        bool result = p->CancelAppointment(id);
        ShowSuccess("Appointment cancelled successfully. Fee refunded.");
    }
}

void SFML_Linkage::ShowMyAppointments(Patient* p)
{
    Storage<Appointment>* appointments = p->GetMyAppointments();
    ShowAllAppointments(*appointments);
}

void SFML_Linkage::ShowMyBills(Patient* p)
{
    window.clear(bgColor);
    DrawHeader("My Bills");
    ShowPatientInfoBar(p);

    float y = 125;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Bill ID", 60, y + 6, 16, accentColor);
    DrawText("Patient", 200, y + 6, 16, accentColor);
    DrawText("Amount (PKR)", 450, y + 6, 16, accentColor);
    DrawText("Status", 680, y + 6, 16, accentColor);
    DrawText("Date", 850, y + 6, 16, accentColor);
    y += 40;

    Storage<Bill>* bills = p->GetMyBills();

    for (int i = 0; i < bills->GetSize(); i++)
    {
        Bill * bill = (*bills)[i];
        ShowBill(bill,y);
        DrawDivider(y + 28);
        y += 32;
    }
    
    DrawText("Total Bills : " + to_string(bills->GetSize()), 60, y + 10, 16, successColor);
    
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

void SFML_Linkage::ShowPayBill(Patient* p)
{
    int id,count = 0,Bindex;
    bool flag = true;

    Storage<Bill>* bills = p->GetMyBills();

    flag = ShowUnpaidBills(*bills);

    if(!flag)
        return;

    do
    {
        flag = true;

        window.clear(bgColor);
        DrawHeader("Pay Bill");
        ShowPatientInfoBar(p);
    
        try
        {
            id = GetIntInput("Enter Bill ID :", 100, 400);

            if(!Validator::ValidateIDinData(id, *bills))
                throw Invalidinput("Bill Does not Exist");
            
            Bindex = bills->GetIndex(id);

            if(!Validator::ValidateToLowerString("unpaid",(*bills)[Bindex]->GetPaymentStatus()))
                throw Invalidinput("Bill Is Paied");

            if(p->GetBalance() < (*bills)[Bindex]->GetAmount())
                throw Insufficientfunds(p->GetBalance(),(*bills)[Bindex]->GetAmount());
        
        }
        catch(Hospitalexception& e)
        {
            ShowError(e.what());
            count++;
            flag = 0;
        }
    }while(count < 3 && !flag);
    
    if(!flag)
    {
        ShowError("Too Many Failed Attempts. Returning To Menu");
        return;
    }

    if (ShowConfirm("Pay Bill ID: " + to_string(id) + "?"))
    {
        p->PayBill((*bills)[Bindex]);
        ShowSuccess("Bill Paid Successfully. Remaining Balance : " + to_string(p->GetBalance()));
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

bool SFML_Linkage::ShowPatientsPendingAppointments(Storage<Appointment>* appointments)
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
    for (int i = 0; i < appointments->GetSize() && y < 730; i++)
    {
        // case insensitive comparison using tolower
        Appointment* app = (*appointments)[i];

        if (Validator::ValidateToLowerString("pending",app->GetAppointmentStatus()))
        {
            Color rowCol = (found % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
            DrawRect(50, y, 1100, 28, rowCol);

            DrawText(to_string(app->GetID()),                                    60,  y + 4, 15, textColor);
            DrawText("Dr. " + app->GetDoctor()->GetFirstName(),                  130, y + 4, 15, textColor);
            DrawText(app->GetDate().GetString(),                                 500, y + 4, 15, textColor);
            DrawText(to_string((int)app->GetDoctor()->GetFee()),                 800, y + 4, 15, textColor);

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

void SFML_Linkage::ShowMyMedicalHistory(Patient* patient)
{
    // ── Step 2: Get Prescriptions ──────────────
    Storage<Perscription>* prescriptions = patient->GetMyPerscriptions();

    if (prescriptions == nullptr || prescriptions->GetSize() == 0)
    {
        window.clear(bgColor);
        DrawHeader("Medical History", patient->GetName());
        DrawRect(200, 300, 800, 100, panelColor, 1, subTextColor);
        DrawCenteredText("No medical records found for this patient.", 340, 20, subTextColor);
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
        return;
    }

    // ── Step 3: Show prescriptions one by one ──
    int  total   = prescriptions->GetSize();
    int  current = 0;
    bool viewing = true;

    while (viewing && window.isOpen())
    {
        Perscription* pr = (*prescriptions)[current];

        window.clear(bgColor);

        // ── Header ──────────────────────────────
        DrawHeader("Medical History", patient->GetName());

        // ── Prescription counter ─────────────────
        DrawText("Prescription " + to_string(current + 1) + " of " + to_string(total),
                 900, 118, 15, subTextColor);

        // ── Prescription Card ────────────────────
        float cardX = 80;
        float cardY = 135;
        float cardW = 1040;
        float cardH = 550;

        // card shadow
        DrawRect(cardX + 4, cardY + 4, cardW, cardH, Color(0, 0, 0, 80));

        // card background
        DrawRect(cardX, cardY, cardW, cardH, Color(250, 248, 240), 1, Color(180, 160, 120));

        // ── Hospital letterhead ──────────────────
        DrawRect(cardX, cardY, cardW, 70, Color(15, 60, 100));
        DrawText("MediCore Hospital", cardX + 20, cardY + 8,  22, Color(255, 255, 255));
        DrawText("Excellence in Healthcare", cardX + 20, cardY + 38, 14, Color(180, 210, 240));

        // Rx symbol
        DrawText("Rx", cardX + cardW - 60, cardY + 12, 36, Color(255, 220, 100));

        // ── Doctor info ──────────────────────────
        DrawRect(cardX, cardY + 70, cardW, 55, Color(235, 240, 250));
        DrawText("Prescribing Doctor:", cardX + 20, cardY + 78, 14, Color(80, 80, 100));
        DrawText("Dr. " + pr->GetDoctor()->GetName(),
                 cardX + 20, cardY + 96, 18, Color(20, 60, 120));
        DrawText(pr->GetDoctor()->GetSpecialization(),
                 cardX + 400, cardY + 96, 16, Color(60, 100, 160));

        // ── Patient info ─────────────────────────
        DrawRect(cardX, cardY + 125, cardW, 55, Color(245, 250, 245));
        DrawText("Patient:", cardX + 20, cardY + 133, 14, Color(80, 100, 80));
        DrawText(patient->GetName(),
                 cardX + 20, cardY + 151, 18, Color(20, 80, 40));
        DrawText("ID: " + to_string(patient->GetID()),
                 cardX + 400, cardY + 151, 16, Color(60, 120, 60));

        // ── Date & Appointment ───────────────────
        DrawRect(cardX, cardY + 180, cardW, 40, Color(230, 235, 245));
        DrawText("Date: " + pr->GetDate().GetString(),
                 cardX + 20, cardY + 190, 15, Color(60, 60, 80));
        DrawText("Appointment ID: " + to_string(pr->GetAppointment()->GetID()),
                 cardX + 400, cardY + 190, 15, Color(60, 60, 80));

        // ── Medicines ────────────────────────────
        DrawRect(cardX, cardY + 220, cardW, 180, Color(255, 255, 255));

        // medicine section header
        DrawRect(cardX + 10, cardY + 228, cardW - 20, 28, Color(200, 220, 240));
        DrawText("MEDICINES", cardX + 20, cardY + 232, 14, Color(20, 60, 120));

        float medY = cardY + 264;
        for (int i = 0; i < pr->GetNumberofMedicines() && i < 6; i++)
        {
            // bullet point
            DrawRect(cardX + 20, medY + 7, 8, 8, Color(20, 100, 180));

            DrawText(string(pr->GetMedicineByIndex(i)),
                     cardX + 40, medY, 16, Color(30, 30, 30));
            medY += 28;
        }

        // ── Notes ────────────────────────────────
        DrawRect(cardX, cardY + 400, cardW, 100, Color(255, 252, 240));

        DrawRect(cardX + 10, cardY + 408, cardW - 20, 28, Color(240, 220, 180));
        DrawText("DOCTOR'S NOTES", cardX + 20, cardY + 412, 14, Color(120, 80, 20));

        DrawText(string(pr->GetNotes()),
                 cardX + 20, cardY + 444, 15, Color(60, 40, 20));

        // ── Signature line ───────────────────────
        DrawRect(cardX, cardY + 500, cardW, 50, Color(230, 230, 235));
        DrawRect(cardX + cardW - 300, cardY + 510, 250, 1, Color(100, 100, 120));
        DrawText("Doctor's Signature", cardX + cardW - 295, cardY + 520, 13, Color(100, 100, 120));

        // ── Navigation ───────────────────────────
        float navY = 710;

        // previous button
        if (current > 0)
        {
            Color prevCol = IsMouseOver(80, navY, 180, 45) ? buttonHover : buttonColor;
            DrawButton("< Previous", 80, navY, 180, 45, prevCol);
        }
        else
        {
            DrawRect(80, navY, 180, 45, Color(50, 50, 60));
            DrawText("< Previous", 110, navY + 13, 16, Color(100, 100, 110));
        }

        // page indicator
        DrawCenteredText(to_string(current + 1) + " / " + to_string(total), navY + 13, 18, subTextColor);

        // next button
        if (current < total - 1)
        {
            Color nextCol = IsMouseOver(940, navY, 180, 45) ? buttonHover : buttonColor;
            DrawButton("Next >", 940, navY, 180, 45, nextCol);
        }
        else
        {
            DrawRect(940, navY, 180, 45, Color(50, 50, 60));
            DrawText("Next >", 970, navY + 13, 16, Color(100, 100, 110));
        }

        // back button
        Color backCol = IsMouseOver(480, navY, 240, 45) ? Color(180, 40, 40) : Color(140, 30, 30);
        DrawButton("Back to Menu", 480, navY, 240, 45, backCol);

        DrawText("Use arrow keys or click to navigate", 350, 768, 14, subTextColor);

        window.display();

        // ── Handle input ─────────────────────────
        bool nextFrame = false;
        while (window.isOpen() && !nextFrame)
        {
            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                    window.close();

                if (event.type == Event::KeyPressed)
                {
                    if (event.key.code == Keyboard::Right && current < total - 1)
                    { current++; nextFrame = true; }

                    else if (event.key.code == Keyboard::Left && current > 0)
                    { current--; nextFrame = true; }

                    else if (event.key.code == Keyboard::Escape)
                    { viewing = false; nextFrame = true; }
                }

                if (event.type == Event::MouseButtonPressed)
                {
                    // next button
                    if (IsMouseOver(940, navY, 180, 45) && current < total - 1)
                    { current++; nextFrame = true; }

                    // previous button
                    else if (IsMouseOver(80, navY, 180, 45) && current > 0)
                    { current--; nextFrame = true; }

                    // back button
                    else if (IsMouseOver(480, navY, 240, 45))
                    { viewing = false; nextFrame = true; }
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

void SFML_Linkage::ShowDoctorInfoBar(Doctor* d)
{
    // info bar beneath header
    DrawRect(0, 70, 1200, 40, Color(10, 30, 50));
    
    // doctor ID
    DrawText("ID: " + to_string(d->GetID()), 20, 78, 16, subTextColor);
    
    // doctor name
    DrawText("Dr. " + d->GetName(), 150, 78, 16, textColor);
    
    // specialization
    DrawText("Specialization: " + d->GetSpecialization(), 500, 78, 16, accentColor);
    
    // fee
    DrawText("Fee: PKR " + to_string((int)d->GetFee()), 950, 78, 16, warningColor);
    
    // divider line
    DrawRect(0, 110, 1200, 1, accentColor);
}

void SFML_Linkage::ShowTodayAppointments(Doctor* doctor)
{
    window.clear(bgColor);
    DrawHeader("Today's Appointments");
    ShowDoctorInfoBar(doctor);

    float y = 125;
    DrawRect(50, y, 1100, 30, panelColor);
    DrawText("Appt ID", 60,  y + 6, 16, accentColor);
    DrawText("Patient Name", 200, y + 6, 16, accentColor);
    DrawText("Time Slot", 500, y + 6, 16, accentColor);
    DrawText("Date", 700, y + 6, 16, accentColor);
    DrawText("Status", 900, y + 6, 16, accentColor);
    y += 40;

    Storage<Appointment>* appointments = doctor->GetMyAppointments();
    
    for (int i = 0; i < appointments->GetSize(); i++)
    {
        Appointment* app = (*appointments)[i];

        if (app->GetDate() == Day::GetTodayDate() && Validator::ValidateToLowerString("pending",app->GetAppointmentStatus()))
        {
            DrawRect(50, y, 1100, 30, panelColor);
            DrawText(to_string(app->GetID()), 60,  y + 6, 14, accentColor);
            DrawText(app->GetPatient()->GetName(), 200, y + 6, 14, accentColor);
            DrawText(app->GetTime().GetString(), 500, y + 6, 14, accentColor);
            DrawText(app->GetDate().GetString(), 700, y + 6, 14, accentColor);
            DrawStatusBadge(app->GetAppointmentStatus(), 900, y + 6);
    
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

void SFML_Linkage::ShowMarkComplete(Doctor* doctor)
{
    int id,count = 0;
    bool flag = 1;

    do
    {
        flag = 1;
        window.clear(bgColor);
        DrawHeader("Mark Appointment Complete");
        ShowDoctorInfoBar(doctor);
        try
        {
            id = GetIntInput("Enter Appointment ID:", 100, 200);

            doctor->ChekAppointmentByID(id);
        }
        catch(const Hospitalexception& e)
        {
            ShowError(e.what());
            flag = 0;
        }
        
        count++;
    }while(count < 3 && !flag);
    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many failed attempts. Returning To menu");
        return;
    }
    
    Appointment* appointment = doctor->GetAppointmentByID(id);

    if (ShowConfirm("Mark Appointment " + to_string(id) + " as Completed?"))
    {
        appointment->SetAppointmentStatus("completed");
        ShowSuccess("Appointment marked as completed.");
    }
}

void SFML_Linkage::ShowMarkNoShow(Doctor* doctor)
{
    int id,count = 0;
    bool flag = 1;

    do
    {
        flag = 1;
        window.clear(bgColor);
        DrawHeader("Mark Appointment No Show");
        ShowDoctorInfoBar(doctor);
        try
        {
            id = GetIntInput("Enter Appointment ID:", 100, 200);

            doctor->ChekAppointmentByID(id);
        }
        catch(const Hospitalexception& e)
        {
            ShowError(e.what());
            flag = 0;
            count++;
        }
        
    }while(count < 3 && !flag);
    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many failed attempts. Returning To menu");
        return;
    }
    
    Appointment* appointment = doctor->GetAppointmentByID(id);

    
    if (ShowConfirm("Mark Appointment " + to_string(id) + " as No-Show?"))
    {
        appointment->SetAppointmentStatus("no-show");
        ShowSuccess("Appointment marked as no-show.");
    }
}

void SFML_Linkage::ShowWritePrescription(Admin* admin, Doctor* d)
{
    // ── Step 1: Get & Validate Appointment ID ──
    int  appId = 0;
    int  count = 0;
    bool flag  = false;

    do
    {
        flag = false;
        window.clear(bgColor);
        DrawHeader("Write Prescription", "Step 1 of 3 — Select Appointment");
        ShowDoctorInfoBar(d);

        // instruction box
        DrawRect(100, 130, 1000, 50, Color(15, 35, 60), 1, accentColor);
        DrawText("Enter the Appointment ID for which you want to write a prescription.",
                 120, 145, 15, subTextColor);

        try
        {
            window.display();
            appId = GetIntInput("Appointment ID:", 400, 230);
            d->ChekAppointmentByID(appId);
            flag = true;
        }
        catch (const Hospitalexception& e)
        {
            ShowError(e.what());
            count++;
        }

    } while (count < 3 && !flag);

    if (!flag)
    {
        ShowError("Too many failed attempts. Returning to menu.");
        return;
    }

    // ── Step 2: Enter Medicines ─────────────────
    MyString medicines[10];
    int      medCount = 0;
    bool     enteringMeds = true;

    while (enteringMeds && window.isOpen())
    {
        window.clear(bgColor);
        DrawHeader("Write Prescription", "Step 2 of 3 — Add Medicines");
        ShowDoctorInfoBar(d);

        // progress bar
        DrawRect(100, 130, 1000, 6, Color(30, 40, 60));
        DrawRect(100, 130, (medCount / 10.f) * 1000, 6, accentColor);

        // instruction
        DrawRect(100, 145, 1000, 45, Color(15, 35, 60), 1, accentColor);
        DrawText("Add up to 10 medicines. Press Escape when done. Format: MedicineName Dosage",
                 120, 158, 14, subTextColor);

        // medicines added so far
        float listY = 200;
        DrawRect(100, listY, 1000, 30, Color(0, 80, 120));
        DrawText("Medicines Added (" + to_string(medCount) + "/10):", 120, listY + 7, 15, accentColor);
        listY += 35;

        for (int i = 0; i < medCount; i++)
        {
            Color rowCol = (i % 2 == 0) ? Color(20, 35, 55) : Color(15, 28, 45);
            DrawRect(100, listY, 1000, 32, rowCol, 1, Color(40, 60, 90));

            // number badge
            DrawRect(108, listY + 6, 22, 20, accentColor);
            DrawText(to_string(i + 1), 113, listY + 8, 13, Color(10, 18, 35));

            DrawText(string(medicines[i].GetString()), 140, listY + 8, 15, textColor);
            listY += 34;
        }

        // empty slots
        for (int i = medCount; i < 10; i++)
        {
            DrawRect(100, listY, 1000, 32, Color(12, 20, 35), 1, Color(30, 40, 55));
            DrawText("Slot " + to_string(i + 1) + " — empty", 140, listY + 8, 14, Color(50, 60, 80));
            listY += 34;

            if (listY > 650) break;  // avoid overflow
        }

        // action buttons at bottom
        float btnY = 720;

        if (medCount > 0)
        {
            // done button
            Color doneCol = IsMouseOver(700, btnY, 200, 45) ? Color(0, 180, 120) : Color(0, 140, 90);
            DrawRect(703, btnY + 3, 200, 45, Color(0,0,0,60));
            DrawRect(700, btnY, 200, 45, doneCol, 2, successColor);
            DrawCenteredText("Done Adding", btnY + 14, 18, Color::White);
        }
        else
        {
            DrawRect(700, btnY, 200, 45, Color(35, 35, 45), 1, Color(60, 60, 70));
            DrawText("Add at least 1 medicine", 710, btnY + 14, 13, Color(70, 70, 80));
        }

        // add medicine input area hint
        DrawRect(100, btnY, 580, 45, Color(15, 35, 60), 1, accentColor);
        DrawText("Type medicine below  |  Esc = finish adding", 120, btnY + 14, 15, subTextColor);

        DrawCenteredText("Press Escape or click Done when finished", 790, 13, subTextColor);

        window.display();

        // get next medicine or finish
        if (medCount < 10)
        {
            string med = GetTextInput(
                "Medicine " + to_string(medCount + 1) + ":",
                120, btnY - 80
            );

            if (med.empty())
            {
                // empty input or Escape — stop adding
                if (medCount > 0)
                    enteringMeds = false;
                else
                    ShowError("Please add at least one medicine.");
            }
            else
            {
                medicines[medCount] = med;
                medCount++;

                if (medCount == 10)
                    enteringMeds = false;  // max reached
            }
        }

        // done button click
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::MouseButtonPressed)
            {
                if (IsMouseOver(700, btnY, 200, 45) && medCount > 0)
                    enteringMeds = false;
            }
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape && medCount > 0)
                    enteringMeds = false;
            }
        }
    }

    if (medCount == 0) return;

    // ── Step 3: Enter Notes ─────────────────────
    window.clear(bgColor);
    DrawHeader("Write Prescription", "Step 3 of 3 — Doctor's Notes");
    ShowDoctorInfoBar(d);

    // medicines summary
    DrawRect(100, 130, 1000, 35, Color(0, 80, 120));
    DrawText("Medicines prescribed: " + to_string(medCount), 120, 142, 15, accentColor);

    float sumY = 170;
    for (int i = 0; i < medCount; i++)
    {
        DrawRect(100, sumY, 1000, 28, (i % 2 == 0) ? Color(20, 35, 55) : Color(15, 28, 45));
        DrawRect(108, sumY + 4, 18, 18, accentColor);
        DrawText(to_string(i + 1), 112, sumY + 6, 12, Color(10, 18, 35));
        DrawText(string(medicines[i].GetString()), 135, sumY + 6, 15, textColor);
        sumY += 30;
    }

    DrawDivider(sumY + 10);

    // notes instruction
    DrawRect(100, sumY + 20, 1000, 45, Color(15, 35, 60), 1, accentColor);
    DrawText("Enter clinical notes, dosage instructions, or special advice for the patient.",
             120, sumY + 32, 14, subTextColor);

    window.display();

    MyString notes = GetTextInput("Doctor's Notes (optional):", 100, sumY + 80);

    // ── Step 4: Review & Confirm ────────────────
    bool reviewing = true;
    while (reviewing && window.isOpen())
    {
        window.clear(bgColor);
        DrawHeader("Write Prescription", "Review & Confirm");
        ShowDoctorInfoBar(d);

        // review card
        float cardX = 80;
        float cardY = 130;
        float cardW = 1040;

        // card header
        DrawRect(cardX, cardY, cardW, 50, Color(15, 60, 100));
        DrawText("MediCore Hospital — Prescription Review", cardX + 20, cardY + 14, 18, Color::White);
        DrawText("Rx", cardX + cardW - 55, cardY + 8, 28, Color(255, 220, 100));
        cardY += 50;

        // appointment info
        DrawRect(cardX, cardY, cardW, 40, Color(235, 240, 250, 20));
        DrawText("Appointment ID: " + to_string(appId), cardX + 20, cardY + 10, 15, subTextColor);
        DrawText("Doctor: Dr. " + d->GetName(), cardX + 300, cardY + 10, 15, subTextColor);
        cardY += 40;

        // medicines
        DrawRect(cardX, cardY, cardW, 30, Color(200, 220, 240, 30));
        DrawText("MEDICINES (" + to_string(medCount) + ")", cardX + 20, cardY + 7, 15, accentColor);
        cardY += 30;

        for (int i = 0; i < medCount; i++)
        {
            DrawRect(cardX, cardY, cardW, 30,
                     (i % 2 == 0) ? Color(15, 28, 45) : Color(20, 35, 55));
            DrawRect(cardX + 10, cardY + 6, 18, 18, accentColor);
            DrawText(to_string(i + 1), cardX + 14, cardY + 8, 12, Color(10, 18, 35));
            DrawText(string(medicines[i].GetString()), cardX + 38, cardY + 7, 15, textColor);
            cardY += 30;
        }

        // notes
        cardY += 5;
        DrawRect(cardX, cardY, cardW, 30, Color(240, 220, 180, 20));
        DrawText("NOTES", cardX + 20, cardY + 7, 15, warningColor);
        cardY += 30;

        DrawRect(cardX, cardY, cardW, 40, Color(15, 28, 45));
        if (notes.GetSize() > 0)
            DrawText(string(notes.GetString()), cardX + 20, cardY + 10, 15, textColor);
        else
            DrawText("No notes added.", cardX + 20, cardY + 10, 15, subTextColor);
        cardY += 50;

        // buttons
        float btnY = cardY + 20;

        Color saveCol = IsMouseOver(700, btnY, 220, 50) ? Color(0, 180, 120) : Color(0, 140, 90);
        Color editCol = IsMouseOver(300, btnY, 220, 50) ? buttonHover : buttonColor;
        Color backCol = IsMouseOver(80,  btnY, 180, 50) ? Color(180, 40, 40) : Color(130, 30, 30);

        DrawRect(703, btnY + 3, 220, 50, Color(0,0,0,60));
        DrawRect(700, btnY, 220, 50, saveCol, 2, successColor);
        DrawButton("Save Prescription", 700, btnY, 220, 50, saveCol);

        DrawButton("Edit Medicines", 300, btnY, 220, 50, editCol);
        DrawButton("Cancel", 80, btnY, 180, 50, backCol);

        DrawCenteredText("Review carefully before saving  |  Y = Save   N = Cancel", btnY + 65, 14, subTextColor);

        window.display();

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) window.close();

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Y)
                {
                    admin->SavePerscription(d, appId, medicines,medCount, notes);
                    ShowSuccess("Prescription saved successfully for Appointment ID: " + to_string(appId));
                    reviewing = false;
                }
                if (event.key.code == Keyboard::N || event.key.code == Keyboard::Escape)
                    reviewing = false;
            }

            if (event.type == Event::MouseButtonPressed)
            {
                // save
                if (IsMouseOver(700, btnY, 220, 50))
                {
                    admin->SavePerscription(d, appId, medicines,medCount, notes);
                    ShowSuccess("Prescription saved for Appointment ID: " + to_string(appId));
                    reviewing = false;
                }
                // edit — go back (just return, user can call again)
                else if (IsMouseOver(300, btnY, 220, 50))
                {
                    ShowWritePrescription(admin, d);  // restart
                    return;
                }
                // cancel
                else if (IsMouseOver(80, btnY, 180, 50))
                    reviewing = false;
            }
        }
    }
}

void SFML_Linkage::ShowPatientMedicalHistory(Doctor* doctor, Storage<Patient>& patients)
{
    // ── Step 1: Get Patient ID ─────────────────
    bool flag  = false;
    int  count = 0;
    int  id    = 0;
    int  Pindex = -1;

    do
    {
        flag = true;
        window.clear(bgColor);
        DrawHeader("View Medical History");
        ShowDoctorInfoBar(doctor);
        window.display();

        try
        {
            id = GetIntInput("Enter Patient ID:", 350, 200);

            if (!Validator::ValidateIDinData(id, patients))
                throw Invalidinput("Patient Does Not Exist");

            Pindex = patients.GetIndex(id);
            
            
        }
        catch (const Hospitalexception& e)
        {
            ShowError(e.what());
            count++;
            flag = false;
        }

    } while (count < 3 && !flag);

    if (!flag || Pindex == -1)
    {
        ShowError("Access denied. Patient not found.");
        return;
    }

    Patient* patient = patients[Pindex];

    ShowMyMedicalHistory(patient);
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

bool SFML_Linkage::ShowDoctorsBySpecialization(Storage<Doctor>& doctors, const MyString& specialization,float& y)
{
    // table header
    y = 125;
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
        // case insensitive comparison using tolower
        bool match = Validator::ValidateToLowerString(specialization,doctors[i]->GetSpecialization());

        if (match)
        {
            Color rowCol = (found % 2 == 0) ? Color(255,255,255,5) : Color(0,0,0,0);
            DrawRect(50, y, 1100, 28, rowCol);

            DrawText(to_string(doctors[i]->GetID()), 60,  y + 4, 15, textColor);
            DrawText("Dr. " + doctors[i]->GetName(), 130, y + 4, 15, textColor);
            DrawText(doctors[i]->GetPhoneNo(), 500, y + 4, 15, textColor);
            DrawText(to_string((int)doctors[i]->GetFee()), 800, y + 4, 15, textColor);

            DrawDivider(y + 28);
            y += 32;
            found++;
        }
    }

    // no doctors found
    if (found == 0)
    {
        ShowError("No doctors found for specialization: " + specialization);
        return 0;
    }
    else
        DrawText(to_string(found) + " doctor(s) found", 60, y + 10, 16, successColor);

    DrawText("Press any key to go back", 50, 760, 15, subTextColor);
    window.display();

    return 1;
}

// ─────────────────────────────────────────────
//  ADMIN MENU
// ─────────────────────────────────────────────

int SFML_Linkage::ShowAdminMenu(Admin* a)
{
    string options[] = 
    {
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

    bool running = true;
    int choice = 11;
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

bool SFML_Linkage::ShowAddDoctor(Storage<Doctor>& doctors, Admin* a)
{
    int count = 0;
    bool flag = 1;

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
        flag = 1;

        window.clear(bgColor); DrawHeader("Add Doctor");
        contact = GetTextInput("Contact (11 digits):", 100, 110);
        try
        {
            if(!Validator::ValidateContact(contact))
                throw Invalidinput("Invaid Input! (11 Digits only,Avoid any Character)");
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Doctor");
            ShowError(a.what());
            flag = 0;
            count++;
            continue;
        }
    
    }while(count <= 3 && !flag);

    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many Wrong attempts. Returning To Menu");
        return flag;
    }    
    
    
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
        flag = 1;

        window.clear(bgColor); DrawHeader("Add Doctor");
        pass   = GetTextInput("Create Password (min 6 chars):", 100, 110);
        try
        {
            if(!Validator::ValidatePassword(pass))
                throw Invalidinput("Invaid Input! Minimum 6 characters and Avoid Spaces");
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Doctor");
            ShowError(a.what());
            count++;
            flag = 0;
        }
    
    }while(count <= 3 && !flag);

    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many Wrong attempts. Returning To Menu");
        return flag;
    }    
    
    
    if (ShowConfirm("Add Dr. " + fname + " " + lname + " (" + spec + ")?"))
    {
        ShowSuccess("Doctor ID : " + to_string(doctors.GetMaxSize()) + " Added Successfully");
        a->AddDoctors(fname,lname,stoi(Age),Gender,contact,pass,spec,fee);
        return 1;
    }

    return 0;
}

bool SFML_Linkage::ShowAddPatient(Storage<Patient>& patients, Admin* a)
{
    int count = 0;
    bool flag  = 1;

    window.clear(bgColor);
    DrawHeader("Add Patient");

    MyString fname  = GetTextInput("First Name:", 100, 110);
    window.clear(bgColor); DrawHeader("Add Patient");
    MyString lname  = GetTextInput("Last Name:", 100, 110);

    MyString contact;
    do
    {
        flag = 1;

        window.clear(bgColor); DrawHeader("Add Patient");
        contact = GetTextInput("Contact (11 digits):", 100, 110);
        
        try
        {
            if(!Validator::ValidateContact(contact))
                throw Invalidinput("Invaid Input! (11 Digits only,Avoid any Character)");
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Patient");
            ShowError(a.what());
            count++;
            flag = 0;
        }
    
    }while(count <= 3 && !flag);

    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many Wrong attempts. Returning To Menu");
        return flag;
    }    
    
    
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
        flag = 1;

        window.clear(bgColor); DrawHeader("Add Patient");
        pass   = GetTextInput("Create Password (min 6 chars):", 100, 110, true);
        try
        {
            if(!Validator::ValidatePassword(pass))
                throw Invalidinput("Invaid Input! Minimum 6 characters and Avoid Spaces");
        }
        catch(Hospitalexception& a)
        {
            window.clear(bgColor); DrawHeader("Add Patient");
            ShowError(a.what());
            count++;
            flag = 0;
            //DrawText(a.what(),500,1000,40,Color::Red);
            
        }
    
    }while(count <= 3 && !flag);

    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many Wrong attempts. Returning To Menu");
        return flag;
    }    
    
    
    if (ShowConfirm("Add Mr. " + fname + " " + lname + "?"))
    {
        ShowSuccess("Patient ID : "+to_string(patients.GetMaxSize())+" Added successfully.");
        //doc = new Patient(id,);
        a->AddPatient(fname,lname,stoi(Age),Gender,contact,pass,fee);
        return 1;
    }

    return 0;
}

void SFML_Linkage::ShowRemoveDoctor(Admin* admin,Storage<Doctor>& Doctors)
{
    
    int Dindex = 0,count = 0,id;
    bool flag = 1;
    do
    {
        flag = 1;

        window.clear(bgColor);
        DrawHeader("Remove Doctor");

        try
        {
            id = GetIntInput("Enter Doctor ID to remove:", 100, 200);
    
            if(!Validator::ValidateIDinData(id,Doctors))
                throw Invalidinput("No Doctor with Such ID");
            Dindex = Doctors.GetIndex(id);
    
            if(Doctors[Dindex]->CheckPendingAppointments())
                throw Hospitalexception("Doctor Has Pending Appointments! ");
            
        }
        catch(Invalidinput& a)
        {
            ShowError(a.what());
            flag = false;
            count++;
        }
        catch(Hospitalexception& a)
        {
            ShowError(a.what());
            flag = false;
            count++;
            return ;
        }
        
    }while(count < 3 && !flag);

    if(count >= 3 && !flag)
    {
        ShowError("Too Many Wrong attempts. Returning To Menu");
        return;
    } 

    if (ShowConfirm("Remove Doctor ID: " + to_string(id) + "? This cannot be undone."))
    {
        admin->RemoveDoctor(id);
        ShowSuccess("Doctor removed successfully.");
    }
    
}

int SFML_Linkage::ShowDischargePatient(Storage<Patient>& Patients)
{
    int Pindex = 0,count = 0,id;
    bool flag = 1;

    do
    {
        flag = 1;
        window.clear(bgColor);
        DrawHeader("Discharge Patient");

        try
        {
            id = GetIntInput("Enter Patient ID to Discharge", 100, 200);

            if(!Validator::ValidateIDinData(id,Patients))
                throw Invalidinput("No Patient with Such ID");
            
            Pindex = Patients.GetIndex(id);
    
            if(Patients[Pindex]->CheckUnpaidBills())
                throw Hospitalexception("Patient Has Unpaid Bills!");
            
        }
        catch(Invalidinput& a)
        {
            ShowError(a.what());
            count++;
            flag = 0;
        }
        catch(Hospitalexception& a)
        {
            ShowError(a.what());
            return flag;
        }

    }while(count < 3 && !flag); 
    
    if(count >= 3 && !flag)
    {
        ShowError("Too Many Wrong attempts. Returning To Menu");
        return 0;
    } 

    if (ShowConfirm("Remove Patient ID: " + to_string(id) + "? This cannot be undone."))
    {        
        return id;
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

void SFML_Linkage::ShowAllPatient(Storage<Patient>& patients)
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
    y += 32;
}

void SFML_Linkage::ShowAllDoctor(Storage<Doctor>& doctors)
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
    DrawStatusBadge(a->GetAppointmentStatus(),800,y + 5);

}

void SFML_Linkage::ShowAllAppointments(Storage<Appointment>& appointments)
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
    DrawStatusBadge(b->GetPaymentStatus(),650,y + 4);
    //DrawText(b->GetPaymentStatus(),                                 650, y + 4, 15, textColor);
    DrawText(b->GetDate().GetString(),                                 850, y + 4, 15, textColor);
}

bool SFML_Linkage::ShowUnpaidBills(Storage<Bill>& bills)
{
    window.clear(bgColor);
    DrawHeader("Unpaid Bills");

    float y = 110;
    int found = 0;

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
            if (Validator::ValidateToLowerString("unpaid", bills[i]->GetPaymentStatus()))
            {
                if(bills[i] != nullptr)
                {
                    Bill* b = bills[i];

                    DrawRect(50, y, 1100, 28, Color(255,255,255,5));
                    DrawText(to_string(b->GetID()),                                    60,  y + 4, 15, textColor);
                    DrawText(b->GetPatient()->GetName(),   160, y + 4, 15, textColor);
                    DrawText("PKR " + to_string((int)b->GetAmount()),                 450, y + 4, 15, textColor);
                    DrawText(b->GetDate().GetString(),                                 650, y + 4, 15, textColor);

                    DrawDivider(y + 28);
                    y += 32;
                    found++;
                }
            }
        }
    }

    if(found == 0)
        ShowError("No UnPaid Bill Found");

    DrawText("Total Bills : " + to_string(found), 60, y + 10, 16, successColor);
    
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

   return found;
}

void SFML_Linkage::ShowSecurityLog(Storage<SecurityLog>& SecuityBreach)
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
    DrawInfoBox("Unpaid Bills Count",       to_string(unpaidBillsCount),  60,  y + 80);
    DrawInfoBox("Total Security Breaches",  to_string(a->GetTotalSecurityBreaches()), 60, y + 160);
    
    y += 260;
    
    DrawDivider(y);
    y += 15;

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