#include"Filehandler.h"
#include"FileNotFound.h"
#include"Hospital.h"

#include<iostream>
using namespace std;
void Filehandler::GetWord(const char* line,char ExtractedWord[],int& start)
{
    int i = 0;
    for (i = 0; line[start] != ';' && line[start] != ',' && line[start] != '\n' && line[start] != ' '&& line[start] != '\0'; i++,start++)
    {
        ExtractedWord[i] = line[start];
    }

    ExtractedWord[i] = '\0';
    
    if(line[start] == ',' || line[start] == ' ')
        start++;
}
void Filehandler::GetSentence(const char* line,char Extractedline[],int& start)
{
    //char Extractedline[20];
    int i = 0;
    for (i = 0; line[start] != ';' && line[start] != ',' && line[start] != '\n'&& line[start] != '\0'; i++,start++)
    {
        Extractedline[i] = line[start];
    }

    Extractedline[i] = '\0';
    
    if(line[start] == ',' || line[start] == ' ')
        start++;

}

int Filehandler::GetInteger(const char* line,int& start)
{
    int ExtractedInteger = 0;

    for (start; line[start] != ',' && line[start] != '\n' && line[start] != '\0'; start++)
    {
        int num;
        num = line[start] - '0';

        ExtractedInteger = ExtractedInteger * 10 + num; 
    }

    if(line[start] == ',')
        start++;

    return ExtractedInteger;
}
float Filehandler::GetFloat(const char* line, int& start)
{
    float ExtractedFloat = 0;

    for (; line[start] != '\n' && line[start] != '.'&& line[start] != '\0';start++)
    {
        int num;
        num = line[start] - '0';

        ExtractedFloat = ExtractedFloat * 10 + num;
    }

    if(line[start] == '.')
    {
        start++;
        float divisor = 10;

        for (; line[start] != '\n' && line[start] != '\0' && line[start] != ',' ;start ++)
        {
            ExtractedFloat += (line[start] - '0' ) / divisor;
            divisor *= 10;
        }
    }
    
    if(line[start] == ',' )
        start++;
    
    return ExtractedFloat;


}

Day Filehandler::GetDay(const char* line,int& start)
{
    int day = 0,month = 0,year = 0;
    for (; line[start] != '/';start++)
    {
        int num;
        num = line[start] - '0';

        day = day * 10 + num;
    }
    if(line[start] == '/')
        start++;
    for (; line[start] != '/';start++)
    {
        int num;
        num = line[start] - '0';

        month = month * 10 + num;
    }
    if(line[start] == '/')
        start++;
    for (; line[start] != ',' && line[start] != '\0' && line[start] != ' ';start++)
    {
        int num;
        num = line[start] - '0';

        year = year * 10 + num;
    }

    if(line[start] == ',' || line[start] == ' ')
        start++;
    
    Day date(day,month,year);
    return date;

}

TimeSlot Filehandler::GetTime(const char* line,int& start)
{
    int hour = 0,min = 0;

    for (; line[start] != ':';start++)
    {
        int num;
        num = line[start] - '0';

        hour = hour * 10 + num;
    }
    if(line[start] == ':')
        start++;
    for (; line[start] != ',' && line[start] != '\n' && line[start] != '\0' && line[start] != '\0';start++)
    {
        int num;
        num = line[start] - '0';

        min = min * 10 + num;
    }

    if(line[start] == ',' || line[start] == ' ')
        start++;

    TimeSlot time(hour,min);

    return time;
}

void Filehandler::LoadPatientRecord(Storage<Patient*>& patient)
{
    ifstream file("patient.txt");
    
    if(!file.is_open())
        throw Filenotfound("patient.txt");
    
    char line[200];
    int start = 0;
    
    file.getline(line,200);
    
    int count = GetInteger(line,start);
    Storage<Patient>::SetCount(count);
    
    for (int i = 0; file.getline(line,200); i++)
    {
        int id = 0,age = 0;
        float balance = 0;
        start = 0;
        //char line[200];
        char fname[30], lname[30], gender[10], phoneNo[12], password[20];
        
        id = GetInteger(line,start);
        GetWord(line,fname,start);
        GetWord(line,lname,start);
        age = GetInteger(line,start);
        GetWord(line,gender,start);
        GetWord(line,phoneNo,start);
        GetWord(line,password,start);
        balance = GetFloat(line,start);

        patient[i] = new Patient(id,fname,lname,age,gender,phoneNo,password,balance);
        //patient.IncreaseCount();
        patient.IncrimentSize();
    }
    file.close();
}

void Filehandler::SavePatientRecord(Storage<Patient*>& Patients)
{
    ofstream file("patient.txt");

    if(!file.is_open())
    {
        throw Filenotfound("patient.txt");
    }
    
    file << Patients; 
    file.close();  
}

void Filehandler::LoadDoctorRecord(Storage<Doctor*>& doctors)
{
    ifstream file("doctor.txt");
    
    if(!file.is_open())
        throw Filenotfound("doctor.txt");
    
    char line[200];    
    int start = 0;
    
    file.getline(line,200);
    
    int count = GetInteger(line,start);
    Storage<Doctor*>::SetCount(count);
    
    for (int i = 0; file.getline(line,200); i++)
    {
        int id = 0,age = 0;
        float fees = 0;
        start = 0;
        
        char fname[30], lname[30], gender[10], phoneNo[12], password[20], specialization[20];
            
        id = GetInteger(line,start);
        GetWord(line,fname,start);
        GetWord(line,lname,start);
        age = GetInteger(line,start);
        GetWord(line,gender,start);
        GetWord(line,phoneNo,start);
        GetWord(line,password,start);
        GetWord(line,specialization,start);
        fees = GetFloat(line,start);
    
        doctors[i] = new Doctor(id,fname,lname,age,gender,phoneNo,password,specialization,fees);
            //patient.IncreaseCount();
        doctors.IncrimentSize();
        
    }
    file.close();
}

void Filehandler::SaveDoctorsRecord(Storage<Doctor*>& Doctors)
{
    ofstream file("doctor.txt");

    if(!file.is_open())
    {
        throw Filenotfound("doctor.txt");
    }
    
    file << Doctors; 
    file.close();

}

void Filehandler::LoadAdminRecord(Admin*& admin)
{
    ifstream file("admin.txt");
    
    if(!file.is_open())
        throw Filenotfound("admin.txt");
    
    //cin.ignore();
    char line[200];
    file.getline(line,200);

    int id = 0,start = 0,age = 0;
    float balance = 0;
    //char line[200];
    char fname[30], lname[30], gender[10], phoneNo[12], password[20], specialization[20];
            
    id = GetInteger(line,start);
    GetWord(line,fname,start);
    GetWord(line,lname,start);
    age = GetInteger(line,start);
    GetWord(line,gender,start);
    GetWord(line,phoneNo,start);
    GetWord(line,password,start);

    admin = admin->Construct(id,fname,lname,age,gender,phoneNo,password);
    file.close();

}

void Filehandler::SaveAdminRecord(Admin*& admin)
{
    ofstream file("admin.txt");

    if(!file.is_open())
    {
        throw Filenotfound("admin.txt");
    }

    file << *admin;
    file.close();

}

void Filehandler::LoadPerscriptions(Hospital* hospital)
{
    ifstream file("perscription.txt");
    
    if(!file.is_open())
        throw Filenotfound("perscription.txt");
    
    char line[200];    
    int start = 0;
    
    file.getline(line,200);
    int count = GetInteger(line,start);
    Storage<Perscription*>::SetCount(count);

    for (int i = 0; file.getline(line,200); i++)
    {
        int Aid = 0,Pid = 0,Did = 0,Persid = 0;
        start = 0;
        //char line[200];
        char notes[100];
        MyString medicines[10];
        char Medicines[10][200];   
        Persid = GetInteger(line,start);
        Aid = GetInteger(line,start);
        Did = GetInteger(line,start);
        Pid = GetInteger(line,start);
        Day Date = GetDay(line,start);

        for (int i = 0; line[start - 1] != ',' || i == 0;)
        {
            GetSentence(line,Medicines[i],start);
            if(line[start] == ';' || line[start - 1] == ',')
            {
                medicines[i] = Medicines[i];
                i++;
            }
            if(line[start] == ';')
                start++;

        }

        GetSentence(line,notes,start);
        hospital->LoadPerscription(Persid,Aid,Did,Pid,Date,medicines,notes);
        
    }
    file.close();
     
}

void Filehandler::SavePerscriptions(Storage<Perscription*>& Perscriptions)
{
    ofstream file("perscription.txt");

    if(!file.is_open())
    {
        throw Filenotfound("perscription.txt");
    }
    
    file << Perscriptions;
    file.close();

}

void Filehandler::LoadBills(Hospital* hospital)
{
    ifstream file("bill.txt");
    
    if(!file.is_open())
        throw Filenotfound("bill.txt");
    
    char line[200];    
    int start = 0;
    
    file.getline(line,200);
    
    int count = GetInteger(line,start);
    Storage<Bill*>::SetCount(count);
    //cin.ignore();
    for (int i = 0; file.getline(line,200); i++)
    {
        int Aid = 0,Pid = 0,bid = 0;
        start = 0;
        float amount;
        char status[15];
        //char line[200];
        bid = GetInteger(line,start);
        Pid = GetInteger(line,start);
        Aid = GetInteger(line,start);
        amount = GetFloat(line,start);
        GetWord(line,status,start);
        Day Date = GetDay(line,start);
        
        hospital->LoadBills(bid,Aid,Pid,amount,status,Date);
        
    }
    file.close();
     
}
void Filehandler::SaveBills(Storage<Bill*>& Bills)
{
    ofstream file("bill.txt");

    if(!file.is_open())
    {
        throw Filenotfound("bill.txt");
    }
    
    file << Bills;
    file.close();

}

void Filehandler::LoadAppointments(Hospital* hospital)
{
    ifstream file("appointment.txt");

    if(!file.is_open())
        throw Filenotfound("appointment.txt");
    
    char line[200];    
    int start = 0;
    file.getline(line,200);
    
    int count = GetInteger(line,start);
    Storage<Appointment*>::SetCount(count);
    //cin.ignore();

    for (int i = 0; file.getline(line,200); i++)
    {
        int Aid = 0,Pid = 0,Did = 0;
        start = 0;
        char status[15];
            //char line[200];
        Aid = GetInteger(line,start);
        Pid = GetInteger(line,start);
        Did = GetInteger(line,start);
        Day Date = GetDay(line,start);
        TimeSlot time = GetTime(line,start);
        GetWord(line,status,start);
    
        hospital->LoadAppointment(Did,Pid,Date,time,status,Aid);
            
    }
    file.close();

}

void Filehandler::SaveAppointments(Storage<Appointment*>& Appointments)
{
    ofstream file("appointment.txt");

    if(!file.is_open())
    {
        throw Filenotfound("appointment.txt");
    }
    
    file << Appointments;
    file.close();

}

void Filehandler::LoadSecurityLog(Hospital* hospital)
{
    ifstream file("securitylog.txt");

    if(!file.is_open())
        throw Filenotfound("securitylog.txt");
    
    char line[200];    
    int start = 0;
    file.getline(line,200);
    
    int count = GetInteger(line,start);
    Storage<SecurityLog*>::SetCount(count);
    //cin.ignore();
    for (int i = 0; file.getline(line,200); i++)
    {
        int id = 0,userID = 0;
        start = 0;
        char userType[20],status[20];
        id = GetInteger(line,start);
        Day date = GetDay(line,start);
        TimeSlot time = GetTime(line,start);
        GetWord(line,userType,start);
        userID = GetInteger(line,start);
        GetWord(line,status,start);
    
        hospital->LoadSecurityLog(id,time,date,userID,userType,status);    
    }
    file.close();

}

void Filehandler::SaveSecurityLog(Storage<SecurityLog*>& SecurityBreach)
{
    ofstream file("securitylog.txt");

    if(!file.is_open())
    {
        throw Filenotfound("securitylog.txt");
    }
    
    file << SecurityBreach;
    file.close();

}
void Filehandler::SaveDischargedRecord(Patient* patient)
{
    ofstream presFile("discharged.txt", ios::app);

    
    if(!presFile.is_open())
        throw Filenotfound("discharged.txt");
    
    presFile << *patient;
    presFile.close();

}