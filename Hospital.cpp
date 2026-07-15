#include"Hospital.h"
#include<iostream>
using namespace std;

int Hospital::count = 0;
Hospital* Hospital::Instance = nullptr;

Hospital::Hospital(SFML_Linkage& G)
{
    Gui = &G;
    
    try
    {
        HospitalRecord.LoadAdminRecord(admin);
        HospitalRecord.LoadPatientRecord(Patients);
        HospitalRecord.LoadDoctorRecord(Doctors);
        HospitalRecord.LoadAppointments(this);
        HospitalRecord.LoadPerscriptions(this);
        HospitalRecord.LoadBills(this);
        LoadDoctor();
        LoadPatient();
        HospitalRecord.LoadSecurityLog(this);
        //Setting admin Record
        admin->SetAppointments(&Appointments);
        admin->SetBills(&Bills);
        admin->SetDoctors(&Doctors);
        admin->SetPatients(&Patients);
        admin->SetPerscriptions(&Perscriptions);
        admin->SetSecurityLog(&SecurityBreach);

    }
    catch(Hospitalexception& a)
    {
        Gui->ShowError(a.what());
    }
}

Hospital* Hospital::Construct(SFML_Linkage& G)
{
    if(count == 0)
    {
       Instance = new Hospital(G);
    }
    
    return Instance;
}

void Hospital::Destroy()
{
    if(Instance != nullptr)
        delete Instance;
        Instance = nullptr;
}

void Hospital::LoadAppointment(const int Aid,const int& Did,const int& Pid,Day& date,TimeSlot& time,const MyString status)
{
    int dindex = Doctors.GetIndex(Did);
    int pindex = Patients.GetIndex(Pid);

    Appointments[Appointments.GetSize()] = new Appointment(Aid,date,time,Doctors[dindex],Patients[pindex],status); 
    Appointments++;
    SortAppointmentsDescending();
}

void Hospital::LoadPerscription(const int PersId,const int& Aid,const int& Did,const int& Pid,const Day& date,const MyString medicines[],const int& MedCount,const MyString& notes)
{
    int dindex = Doctors.GetIndex(Did);
    int pindex = Patients.GetIndex(Pid);
    int aindex = Appointments.GetIndex(Aid);

    Perscriptions[Perscriptions.GetSize()] = new Perscription(PersId,Patients[pindex],Doctors[dindex],Appointments[aindex],date,medicines,MedCount,notes); 
    Perscriptions++;
    SortPerscriptionsAsending();
}

void Hospital::LoadBills(const int BillId,const int& Aid,const int& Pid,const float& amount,const char* status,Day& date)
{
    int pindex = Patients.GetIndex(Pid);
    int aindex = Appointments.GetIndex(Aid);

    Bills[Bills.GetSize()] = new Bill(BillId,Patients[pindex],Appointments[aindex],amount,date,status); 
    Bills++;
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
            if(Appointments[j]->GetPatient() == Patients[i])
            {
                Patients[i]->Bookappointment(Appointments[j]);
            }
        }

        for (int j = 0; j < Bills.GetSize(); j++)
        {
            if(Bills[j]->GetPatient() == Patients[i])
            {
                Patients[i]->AddBill(Bills[j]);
            }
        }

        for(int j = 0; j < Perscriptions.GetSize(); j++)
        {
            if(Perscriptions[j]->GetPatient() == Patients[i])
            {
                Patients[i]->AddPerscription(Perscriptions[j]);
            }
        }
    }  
}

void Hospital::LoadSecurityLog(const int& id,TimeSlot& time,Day& date,const int& userID,const MyString& userType,const MyString& status)
{
    SecurityBreach[SecurityBreach.GetSize()] = new SecurityLog(id,time,date,userID,userType,status); 
    SecurityBreach++;
}

void Hospital::Login()
{
    int choice = 0;
    count = 0;
    bool flag = 1;
    int id;
    string password;
    MyString pass;
            
    do
    {
        choice = 0;
        choice = Gui->ShowLoginScreen();
        switch (choice)
        {
            case 1:
            {
                count = 0;
                int pindex = 0;
                
                do
                {
                    try
                    {
                        flag = true;
                        if (!Gui->ShowLogin("Patient", id, password))
                        {
                            count++;
                            continue;    
                        }
                        if (!Validator::ValidateIDinData(id,Patients))
                        {
                            throw Invalidinput("Patient Does Not Exist");
                        }
                        
                        pass = password;
                        pindex = Patients.GetIndex(id);
                        
                        if (pass != Patients[pindex]->GetPassword())
                        {
                            throw Invalidinput("Password Does Not Match");    
                        }
        
                        int sindex = SecurityBreach.GetIndex(id);
                        
                        if (sindex != -1 && SecurityBreach[sindex]->GetUserType() == "Patient")
                        {
                            if ((Day::GetTodayDate() > SecurityBreach[sindex]->GetDate() + 3))
                            {
                                throw Hospitalexception("Account Locked due to multiple failed login attempts. Contact admin.");
                            }
                        }
                        
                    }
                    catch(Hospitalexception& e)
                    {
                        Gui->ShowError(e.what());
                        count++;
                        flag = false;
                    }
    
                } while (count < 3 && Gui->IsOpen() && !flag);
    
                if(count < 3)
                    PatientMenu(Patients[pindex]);
    
                if(count >= 3)
                {
                    SecurityBreach[SecurityBreach.GetSize()] = new SecurityLog(SecurityBreach.GetMaxSize(),TimeSlot::GetTodayTime(),Day::GetTodayDate(),id,"Patient","Failed Login Attempt");
                    ++SecurityBreach;
                    Gui->ShowError("Account Locked Because of Failed Login Attempts.Returning to main menu.");
                    
                }
                
                break;
            }
            case 2:
            {
                count = 0;
                int dindex;
                
                do
                {
                    flag = true;
    
                          
                    try
                    {
                        if (!Gui->ShowLogin("Doctor", id, password))
                        {
                            count++;
                            continue;    
                        }

                        pass = password;
    
                        if(!Validator::ValidateIDinData(id,Doctors))
                            throw Invalidinput("Invalid ID");
                        
                        dindex = Doctors.GetIndex(id);
    
                        if(!Doctors[dindex]->login(pass))
                            throw Invalidinput("Incorrect Password");
    
                        int sindex = SecurityBreach.GetIndex(id);
    
                        if (sindex != -1 && SecurityBreach[sindex]->GetUserType() == "Doctor")
                        {
                            if (Day::GetTodayDate() > SecurityBreach[sindex]->GetDate() + 3)
                            {   
                                Gui->ShowError("Account Locked due to multiple failed login attempts. Contact admin.");
                                break;
                            }
                            
                        }
                    }       
                    catch(Hospitalexception& a)
                    {
                        Gui->ShowError(a.what());
                        count++;
                        flag = 0;   
                    }
    
                    
    
                } while (count < 3 && Gui->IsOpen() && !flag);
                
                if(count < 3)
                    DoctorMenu(Doctors[dindex]);
                
                if(count >= 3)
                {
                    SecurityBreach[SecurityBreach.GetMaxSize()] = new SecurityLog(SecurityBreach.GetMaxSize(),TimeSlot::GetTodayTime(),Day::GetTodayDate(),id,"Doctor","Failed Login Attempt");
                    ++SecurityBreach;
                    Gui->ShowError("Account Locked due to multiple failed login attempts. Contact admin.");
                    
                }
                break;
            }
            case 3:
            {
                count = 0;
    
                do
                {
                    flag = 1;
    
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
                        if (Day::GetTodayDate() > SecurityBreach[sindex]->GetDate() + 3)
                        {
                            Gui->ShowError("Account Locked due to multiple failed login attempts. Contact admin.");
                            break;
                        }
                    }
                   
                } while (count <= 3 && Gui->IsOpen() && !flag);
    
                if(count < 3)
                    AdminMenu();
    
                if(count >= 3)
                {
                    SecurityBreach[SecurityBreach.GetMaxSize()] = new SecurityLog(SecurityBreach.GetMaxSize(),TimeSlot::GetTodayTime(),Day::GetTodayDate(),id,"Admin","Failed Login Attempt");
                    SecurityBreach++;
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

void Hospital::AdminMenu()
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
                Gui->ShowAddPatient(Patients, admin);
                break;

            case 3:
                Gui->ShowRemoveDoctor(admin, Doctors);
                break;

            case 4:
                Gui->ShowAllPatient(Patients);
                break;

            case 5:
                Gui->ShowAllDoctor(Doctors);
                break;

            case 6:
                Gui->ShowAllAppointments(Appointments);
                break;

            case 7:
                Gui->ShowUnpaidBills(Bills);
                break;

            case 8:
            {
                int Pid = Gui->ShowDischargePatient(Patients);
                if(Pid)
                {
                    int Pindex = Patients.GetIndex(Pid);
                    HospitalRecord.SaveDischargedRecord(Patients[Pindex]);
                    admin->DischargePatient(Pid);
                    Gui->ShowSuccess("Patient Removed Successfully");
                }
                break;
            }

            case 9:
                Gui->ShowSecurityLog(SecurityBreach);
                break;

            case 10:                
                Gui->ShowDailyReport(admin);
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
                Gui->ShowTodayAppointments(doctor);
                break;
            case 2:
                Gui->ShowMarkComplete(doctor);
                break;
            case 3:
                Gui->ShowMarkNoShow(doctor);
                break;
            case 4:
                Gui->ShowWritePrescription(admin, doctor);
                break;
            case 5:
                Gui->ShowPatientMedicalHistory(doctor,Patients);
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
                float y = 110;
                int Dindex = 0,Did = 0;
                Day date;
                TimeSlot time;

                Gui->Clear();
                Gui->DrawHeader("Book Appointment");
                Gui->ShowPatientInfoBar(patient);
                string spec = Gui->GetTextInput("Enter Doctor's Specialization : ", 100, 120);
                
                MyString Specialization = spec;

                bool flag = 1;

                if(flag)
                {
                    do 
                    {
                        Gui->Clear();
                        Gui->DrawHeader("Book Appointment");
                        Gui->ShowPatientInfoBar(patient);

                        flag = Gui->ShowDoctorsBySpecialization(Doctors,Specialization,y);

                        Gui->DrawText("Enter Doctor ID to book appointment : ", 100, y + 120, 20, Gui->GetAccentColor());
                        Did = Gui->GetIntInput("Enter Doctor ID", 100, y + 160);
    
                        Dindex = 0;
                        
                        try
                        {

                            if(!Validator::ValidateIDinData(Did,Doctors))
                            {
                                throw Invalidinput("Invalid Input Doctor ID does not Exist ");
                            }
                            else
                            {
                                flag = 1;
                                Dindex = Doctors.GetIndex(Did);
                    
                                if(!Validator::ValidateToLowerString(Specialization,Doctors[Dindex]->GetSpecialization()))
                                    throw Invalidinput("Doctor does not have required Specialization ");
                            }
                        }
                        catch(Hospitalexception& a)
                        {
                            Gui->ShowError(a.what());
                            count++;  
                            flag = 0;
                        }

                    }while( count < 3 && !flag);
        
                    if (count >= 3)
                    {
                        Gui->ShowError("Too many failed attempts. Returning to menu.");
                        flag = 0;
                    }
                    else
                        flag = Gui->ShowBookAppointment(patient,Doctors[Dindex],time,date);


                }
   
                if(flag)
                {
                    int appId = admin->SaveAppointment(patient,Doctors[Dindex],time,date);
                    admin->SaveBill(patient,appId,date,Doctors[Dindex]->GetFee());
                    Gui->ShowSuccess("Appointment with ID " + to_string(appId) + " Is Booked.");
                }

                break;   
            }
            case 2:
            {
                Gui->ShowCancelAppointment(patient);
                break;
            }
            case 3:
            {
                Gui->ShowMyAppointments(patient);
                break;
            }
            case 4:
            {
                Gui->ShowMyMedicalHistory(patient);
                break;
            }
            case 5:
            {
                Gui->ShowMyBills(patient);
                break;
            }
            case 6:
            {
                Gui->ShowPayBill(patient);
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

void Hospital::SortAppointmentsDescending()
{
    for (int i = 1; i < Appointments.GetSize(); i++)
    {
        Day key = Appointments[i]->GetDate();
        TimeSlot key1 = Appointments[i]->GetTime();

        Appointment* item = Appointments[i];

        int j = i - 1;
        while(j >= 0 && ((Appointments[j]->GetTime() > key1 && Appointments[j]->GetDate() == key) || Appointments[j]->GetDate() > key))
        {
            Appointments[j + 1] = Appointments[j];
            j--;
        }
        Appointments[j + 1] = item;
    }
}

void Hospital::SortPerscriptionsAsending()
{
    for (int i = 1; i < Perscriptions.GetSize(); i++)
    {
        Day key = Perscriptions[i]->GetDate();
        Perscription* item = Perscriptions[i];

        int j = i - 1;
        while(j >= 0 && !(Perscriptions[j]->GetDate() > key))
        {
            Perscriptions[j + 1] = Perscriptions[j];
            j--;
        }
        Perscriptions[j + 1] = item;
    }
}

Hospital::~Hospital()
{
    HospitalRecord.SavePatientRecord(Patients);
    HospitalRecord.SaveDoctorsRecord(Doctors);
    HospitalRecord.SaveAdminRecord(admin);
    HospitalRecord.SavePerscriptions(Perscriptions);
    HospitalRecord.SaveAppointments(Appointments);
    HospitalRecord.SaveBills(Bills);
    HospitalRecord.SaveSecurityLog(SecurityBreach);
    
    Perscriptions.DeleteAll();
    Bills.DeleteAll();
    Appointments.DeleteAll();
    SecurityBreach.DeleteAll();
    Patients.DeleteAll();
    Doctors.DeleteAll();
    admin->Destroy();
}