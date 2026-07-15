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
        int num = 0;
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

    for (; line[start] != '\n' && line[start] != '.'&& line[start] != '\0' && line[start] != ',';start++)
    {
        int num = 0;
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
        int num = 0;
        num = line[start] - '0';

        day = day * 10 + num;
    }
    if(line[start] == '/')
        start++;
    for (; line[start] != '/';start++)
    {
        int num = 0;
        num = line[start] - '0';

        month = month * 10 + num;
    }
    if(line[start] == '/')
        start++;
    for (; line[start] != ',' && line[start] != '\0' && line[start] != ' ' && line[start] != '\n';start++)
    {
        int num = 0;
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


void Filehandler::LoadPatientRecord(Storage<Patient>& patient)
{
    file.open("patient.txt",ios::in);
    
    if(!Validator::ValidateFile(file))
        throw Filenotfound("patient.txt");

    
    char line[200];
    int start = 0;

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
        patient++;
    }
    file.close();
}

void Filehandler::SavePatientRecord(Storage<Patient>& Patients)
{
    file.open("patient.txt",ios::out);

    if(!Validator::ValidateFile(file))
        throw Filenotfound("patient.txt");
    
    file << Patients; 

    file.close();  
}

void Filehandler::LoadDoctorRecord(Storage<Doctor>& doctors)
{
    file.open("doctor.txt",ios::in);
    
    if(!Validator::ValidateFile(file))
        throw Filenotfound("doctor.txt");
    
    char line[200];    
    int start = 0;
    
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
        doctors++;
        
    }
    file.close();
}

void Filehandler::SaveDoctorsRecord(Storage<Doctor>& Doctors)
{
    file.open("doctor.txt",ios::out);

    if(!Validator::ValidateFile(file))
    {
        throw Filenotfound("doctor.txt");
    }
    
    file << Doctors; 
    file.close();

}

void Filehandler::LoadAdminRecord(Admin*& admin)
{
    file.open("admin.txt",ios::in);
    
    if(!Validator::ValidateFile(file))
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
    file.open("admin.txt",ios::out);
    
    if(!Validator::ValidateFile(file))
    {
        throw Filenotfound("admin.txt");
    }

    file << *admin;

    file.close();

}

void Filehandler::LoadPerscriptions(Hospital* hospital)
{
    file.open("perscription.txt",ios::in);
    
    if(!Validator::ValidateFile(file))
        throw Filenotfound("perscription.txt");
    
    char line[200];    
    int start = 0;

    for (int i = 0; file.getline(line,200); i++)
    {
        int Aid = 0,Pid = 0,Did = 0,Persid = 0;
        start = 0;
        //char line[200];
        char notes[100];
        MyString medicines[10];
        char Medicine[200];   
        Persid = GetInteger(line,start);
        Aid = GetInteger(line,start);
        Pid = GetInteger(line,start);
        Did = GetInteger(line,start);
        Day Date = GetDay(line,start);

        int MedCount = 0;
        
        for (int i = 0; line[start - 1] != ',' || i == 0;)
        {
            GetSentence(line,Medicine,start);

            if(line[start] == ';' || line[start - 1] == ',')
            {
                medicines[i] = Medicine;
                i++;
                MedCount++;
            }
            if(line[start] == ';')
                start++;

        }

        GetSentence(line,notes,start);
        
        hospital->LoadPerscription(Persid,Aid,Did,Pid,Date,medicines,MedCount,notes);
        
    }
    file.close();
     
}

void Filehandler::SavePerscriptions(Storage<Perscription>& Perscriptions)
{
    file.open("perscription.txt",ios::out);

    if(!Validator::ValidateFile(file))
    {
        throw Filenotfound("perscription.txt");
    }
    
    file << Perscriptions;
    file.close();

}

void Filehandler::LoadBills(Hospital* hospital)
{
    file.open("bill.txt",ios::in);
    
    if(!Validator::ValidateFile(file))
        throw Filenotfound("bill.txt");
    
    char line[200];    
    int start = 0;

    for (int i = 0; file.getline(line,200); i++)
    {
        int Aid = 0,Pid = 0,bid = 0;
        start = 0;
        float amount = 0;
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

void Filehandler::SaveBills(Storage<Bill>& Bills)
{
    file.open("bill.txt",ios::out);

    if(!Validator::ValidateFile(file))
    {
        throw Filenotfound("bill.txt");
    }
    
    file << Bills;

    file.close();

}

void Filehandler::LoadAppointments(Hospital* hospital)
{
    file.open("appointment.txt",ios::in);

    if(!Validator::ValidateFile(file))
        throw Filenotfound("appointment.txt");
    
    char line[200];    
    int start = 0;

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
    
        hospital->LoadAppointment(Aid,Did,Pid,Date,time,status);
            
    }
    file.close();

}

void Filehandler::SaveAppointments(Storage<Appointment>& Appointments)
{
    file.open("appointment.txt",ios::out);

    if(!Validator::ValidateFile(file))
    {
        throw Filenotfound("appointment.txt");
    }
    
    file << Appointments;

    file.close();

}

void Filehandler::LoadSecurityLog(Hospital* hospital)
{
    file.open("securitylog.txt",ios::in);

    if(!Validator::ValidateFile(file))
        throw Filenotfound("securitylog.txt");
    
    char line[200];    
    int start = 0;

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

void Filehandler::SaveSecurityLog(Storage<SecurityLog>& SecurityBreach)
{
    file.open("securitylog.txt",ios::out);

    if(!Validator::ValidateFile(file))
    {
        throw Filenotfound("securitylog.txt");
    }
    
    file << SecurityBreach;
    file.close();

}

void Filehandler::SaveDischargedRecord(Patient* patient)
{
    file.open("discharged.txt",ios::app);

    
    if(!Validator::ValidateFile(file))
        throw Filenotfound("discharged.txt");
    
    file << *patient;

    file.close();

}