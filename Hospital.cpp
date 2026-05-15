#include"Hospital.h"
#include<iostream>
using namespace std;

Hospital::Hospital(SFML_Linkage& G)
{
    Gui = &G;
}
void Hospital::LoadAllFiles()
{
    try
    {
       
        Filehandler files;
        files.LoadPatientRecord(Patients);
        files.LoadDoctorRecord(Doctors);
        files.LoadAdminRecord(admin);
        files.LoadAppointments(this);
        files.LoadPerscriptions(this);
        files.LoadBills(this);
        files.LoadSecurityLog(this);
    }
    catch(Hospitalexception& a)
    {
        Gui->ShowError(a.what());
    }
}
void Hospital::LoadAppointment(const int& Did,const int& Pid,Day& date,TimeSlot& time,const string status,const int Aid = Storage<Appointment*>::GetCount())
{
    int dindex = Doctors.GetIndex(Did);
    int pindex = Patients.GetIndex(Pid);

    Appointments[Appointments.GetSize()] = new Appointment(Aid,date,time,Doctors[dindex],Patients[pindex]); 
    Appointments.IncrimentSize();
    SortAppointmentsAscending(Appointments);
}

void Hospital::LoadPerscription(const int PersId,const int& Aid,const int& Did,const int& Pid,const Day& date,const MyString medicines[],const MyString& notes)
{
    int dindex = Doctors.GetIndex(Did);
    int pindex = Patients.GetIndex(Pid);
    int aindex = Appointments.GetIndex(Aid);

    Perscriptions[Perscriptions.GetSize()] = new Perscription(PersId,Patients[pindex],Doctors[dindex],Appointments[aindex],date,medicines,notes); 
    Perscriptions.IncrimentSize();
    SortPerscriptionsDesending(Perscriptions);
}

void Hospital::LoadBills(const int BillId,const int& Aid,const int& Pid,const float& amount,const char* status,Day& date)
{
    int pindex = Patients.GetIndex(Pid);
    int aindex = Appointments.GetIndex(Aid);

    Bills[Bills.GetSize()] = new Bill(BillId,Patients[pindex],Appointments[aindex],amount,date,status); 
    Bills.IncrimentSize();
}

void Hospital::LoadDoctor()
{
    for (int i = 0; i < Doctors.GetSize(); i++)
    {
        for (int j = 0; j < Appointments.GetSize(); j++)
        {
            if(Appointments[j]->GetDoctor() == Doctors[i])
            {
                Doctors[i]->AddAppointment(Appointments[j]);
            }
        }

        for (int i = 0; i < Perscriptions.GetSize(); i++)
        {
            if(Perscriptions[i]->GetDoctor() == Doctors[i])
            {
                Doctors[i]->WritePerscription(Perscriptions[i]);
            }
        }
    }  
}

void Hospital::LoadPatient()
{
    for (int i = 0; i < Patients.GetSize(); i++)
    {
        for (int j = 0; j < Appointments.GetSize(); j++)
        {
            if(Appointments[j]->ComparePID(Patients[i]))
            {
                Patients[i]->Bookappointment(Appointments[j]);
            }
        }

        for (int i = 0; i < Bills.GetSize(); i++)
        {
            if(Bills[i]->ComparePID(Patients[i]))
            {
                Patients[i]->AddBill(Bills[i]);
            }
        }
    }  
}

void Hospital::LoadSecurityLog(const int& id,TimeSlot& time,Day& date,const int& userID,const MyString& userType,const MyString& status)
{
    SecurityBreach[SecurityBreach.GetSize()] = new SecurityLog(id,time,date,userID,userType,status); 
    SecurityBreach.IncrimentSize();
}
void Hospital::SaveAllFiles()
{
    Filehandler files;
    files.SavePatientRecord(Patients);
    files.SaveDoctorsRecord(Doctors);
    files.SaveAdminRecord(admin);
    files.SavePerscriptions(Perscriptions);
    files.SaveAppointments(Appointments);
    files.SaveBills(Bills);
    files.SaveSecurityLog(SecurityBreach);
}
void Hospital::Login()
{
    int choice = 0;
    do
    {
        choice = 0;
        choice = Gui->ShowLoginScreen();
        int count = 0;
    switch (choice)
    {
        case 1:
        {
            count = 0;
            int id,pindex = 0;
            string password;
            MyString pass;
            do
            {
                if (!Gui->ShowLogin("Patient", id, password))
                {
                    count++;
                    continue;    
                }
                pass = password;
                pindex = Patients.GetIndex(id);
                if (pindex == -1)
                {
                    Gui->ShowError("Patient not found.");
                    count++;
                    continue;
                }
                else if (!Patients[pindex]->login(pass))
                {
                    Gui->ShowError("Incorrect password.");
                    count++;
                    continue;
                }

                int sindex = SecurityBreach.GetIndex(id);
                if (sindex != -1 && SecurityBreach[sindex]->GetUserType() == "Patient")
                {
                    if (!(Day::GetTodayDate() == SecurityBreach[sindex]->GetDate() + 3))
                    {
                        Gui->ShowError("Account Locked due to multiple failed login attempts. Contact admin.");
                        break;
                    }
                }
                else
                {
                    break;
                }

            } while (count < 3 && Gui->IsOpen() );
            if(count < 3)
                PatientMenu(Patients[pindex]);
            if(count >= 3)
            {
                SecurityBreach[SecurityBreach.GetSize()] = new SecurityLog(SecurityBreach.GetSize() + 1,TimeSlot::GetTodayTime(),Day::GetTodayDate(),id,"Patient","Failed Login Attempt");
                SecurityBreach.IncrimentSize();
                Storage<SecurityLog>::IncreaseCount();
                Gui->ShowError("Account Locked. Returning to main menu.");
                
            }
            
            break;
        }
        case 2:
        {
            count = 0;
            int id = 0;
            string password;
            MyString pass;
            int dindex;
            do
            {
                if (!Gui->ShowLogin("Doctor", id, password))
                {
                    count++;
                    continue;    
                }      
                pass = password;
                try
                {
                    if(!Validator::ValidateIDinData(id,Doctors))
                        throw Invalidinput("Invalid ID");
                    
                    dindex = Doctors.GetIndex(id);

                    if(!Doctors[dindex]->login(pass))
                        throw Invalidinput("Incorrect Password");
                }       
                catch(Hospitalexception& a)
                {
                    Gui->ShowError(a.what());
                    count++;   
                }

                int sindex = SecurityBreach.GetIndex(id);
                if (sindex != -1 && SecurityBreach[sindex]->GetUserType() == "Doctor")
                {
                    if (!(Day::GetTodayDate() > SecurityBreach[sindex]->GetDate() + 3))
                    {   
                        Gui->ShowError("Account Locked due to multiple failed login attempts. Contact admin.");
                        break;
                    }
                    
                }
                else
                    break;

            } while (count < 3 && Gui->IsOpen() );
            if(count < 3)
                DoctorMenu(Doctors[dindex]);
            if(count >= 3)
            {
                SecurityBreach[SecurityBreach.GetSize()] = new SecurityLog(SecurityBreach.GetSize() + 1,TimeSlot::GetTodayTime(),Day::GetTodayDate(),id,"Doctor","Failed Login Attempt");
                SecurityBreach.IncrimentSize();
                Storage<SecurityLog>::IncreaseCount();
                Gui->ShowError("Account Locked. Returning to main menu.");
                
            }
            break;
        }
        case 3:
        {
            count = 0;
            int id;
            string password;
            MyString pass;
            do
            {
                if (!Gui->ShowLogin("Admin", id, password))
                {
                    count++;
                    continue;    
                }
                pass = password;
                try
                {
                    if(admin->GetID() != id)
                        throw Invalidinput("Invalid ID");
                }       
                catch(Hospitalexception& a)
                {
                    Gui->ShowError(a.what());
                    count++;   
                }

                int sindex = SecurityBreach.GetIndex(id);
                
                if (sindex != -1 && SecurityBreach[sindex]->GetUserType() == "Admin")
                {
                    if (!(Day::GetTodayDate() > SecurityBreach[sindex]->GetDate() + 3))
                    {
                        Gui->ShowError("Account Locked due to multiple failed login attempts. Contact admin.");
                        break;
                    }
                }
                else
                    break;
            
            } while (count < 3 && Gui->IsOpen() );
            if(count < 3)
                AdminMenu(admin);
            if(count >= 3)
            {
                SecurityBreach[SecurityBreach.GetSize()] = new SecurityLog(SecurityBreach.GetSize() + 1,TimeSlot::GetTodayTime(),Day::GetTodayDate(),id,"Admin","Failed Login Attempt");
                SecurityBreach.IncrimentSize();
                Storage<SecurityLog>::IncreaseCount();
                Gui->ShowError("Account Locked. Returning to main menu.");
            
            }
            break;
        }
        case 4:
            Gui->Close();
            break;
        default:
            break;
        }   
    } while (choice != 4);
    
}

Hospital::~Hospital()
{
    SaveAllFiles();
    for (int i = 0; i < Doctors.GetSize(); i++)
    {
        delete Doctors[i];
    }
    for (int i = 0; i < Patients.GetSize(); i++)
    {
        delete Patients[i];
    }
    for (int i = 0; i < Appointments.GetSize(); i++)
    {
        delete Appointments[i];
    }
    for (int i = 0; i < Bills.GetSize(); i++)
    {
        delete Bills[i];
    }
    for (int i = 0; i < Perscriptions.GetSize(); i++)
    {
        delete Perscriptions[i];
    }
    for (int i = 0; i < SecurityBreach.GetSize(); i++)
    {
        delete SecurityBreach[i];
    }
}

void Hospital::AdminMenu(Admin* admin)
{
    int choise = 0;

    do
    {
        choise = Gui->ShowAdminMenu(admin);

        switch (choise)
        {
            case 1:
                Gui->ShowAddDoctor(Doctors, admin);
                break;

            case 2:
                Gui->ShowRemoveDoctor(admin, Doctors);
                break;

            case 3:
                Gui->ShowAllPatient(Patients);
                break;

            case 4:
                Gui->ShowAllDoctor(Doctors);
                break;

            case 5:
                Gui->ShowAllAppointments(Appointments);
                break;

            case 6:
                Gui->ShowUnpaidBills(Bills);
                break;

            case 7:
            {
                bool flag1 = Gui->ShowDischargePatient(admin, Patients);
                SaveAllFiles();
                break;
            }

            case 8:
                Gui->ShowDailyReport(admin);
                break;

            case 9:
                Gui->ShowSecurityLog(SecurityBreach);
                break;

            case 10:
                Gui->ShowAddPatient(Patients, admin);
                break;

            case 11:
                // Logout
                break;

            default:
                break;
        }

    } while (choise != 11);
}    
    
void Hospital::DoctorMenu(Doctor* doctor)
{
    int choice;
    do
    {
        choice = Gui->ShowDoctorMenu(doctor);

        switch (choice)
        {
            case 1:
                Gui->ShowTodayAppointments(doctor, Appointments);
                break;
            case 2:
                Gui->ShowMarkComplete(doctor, Appointments);
                break;
            case 3:
                Gui->ShowMarkNoShow(doctor, Appointments);
                break;
            case 4:
                Gui->ShowWritePrescription(this, doctor, Appointments);
                break;
            case 5:
                Gui->ShowPatientMedicalHistory(Perscriptions, Patients);
                break;
            case 6:
                return;
                break;
            default:
                break;
        }
    }while(choice != 6);
}

void Hospital::PatientMenu(Patient* patient)
{
    int choice;
    do
    {
        choice = Gui->ShowPatientMenu(patient);
        switch (choice)
        {
            case 1:
            {
                bool flag =Gui->ShowBookAppointment(patient, Doctors,Appointments[Appointments.GetSize()]);
                if(flag)
                {
                    Appointments.IncrimentSize();
                    Bills[Bills.GetSize()] = new Bill(Storage<Bill*>::GetCount(),patient,Appointments[Appointments.GetSize()],patient->GetBalance(),Appointments[Appointments.GetSize()]->GetDate(),"UnPaied");
                    Bills.IncrimentSize();
                    Storage<Bill*>::IncreaseCount();
                    patient->AddBill(Bills[Bills.GetSize() - 1]);
                }
                break;
            }
            case 2:
            {
                Gui->ShowCancelAppointment(patient,Appointments);
                break;
            }
            case 3:
            {
                Gui->ShowMyAppointments(patient,Appointments);
                break;
            }
            case 4:
            {
                Gui->ShowPatientMedicalHistory(Perscriptions,Patients);
                break;
            }
            case 5:
            {
                Gui->ShowMyBills(patient,Bills);
                break;
            }
            case 6:
            {
                Gui->ShowPayBill(patient,Bills);
                break;
            }
            case 7:
                Gui->ShowTopUp(patient);
                break;
            default:
                break;
        }

    }while(choice != 8);
}

void Hospital::SortAppointmentsAscending(Storage<Appointment*>& appointments)
{
    for (int i = 1; i < appointments.GetSize(); i++)
    {
        Day key = appointments[i]->GetDate();
        Appointment* item = appointments[i];

        int j = i - 1;
        while(j >= 0 && appointments[j]->GetDate() > key)
        {
            appointments[j + 1] = appointments[j];
            j--;
        }
        appointments[j + 1] = item;
    }
}

void Hospital::SortPerscriptionsDesending(Storage<Perscription*>& perscriptions)
{
    for (int i = 1; i < perscriptions.GetSize(); i++)
    {
        Day key = perscriptions[i]->GetDate();
        Perscription* item = perscriptions[i];

        int j = i - 1;
        while(j >= 0 && !(perscriptions[j]->GetDate() > key))
        {
            perscriptions[j + 1] = perscriptions[j];
            j--;
        }
        perscriptions[j + 1] = item;
    }
}