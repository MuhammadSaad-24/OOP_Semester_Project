#ifndef BILL
#define BILL

#include"Patient.h"
#include"appointment.h"
#include"Date.h"
class Patient;
class Appointment;

class Bill
{
private:
    const int BillID;
    Patient* patient;
    Appointment* appointment;
    Day Date;
    MyString PaymentStatus;
    float Amount;
public:
    Bill(const int&,Patient*&,Appointment*,const float& amount,const Day&,const MyString&);
    int GetID() const;
    Day GetDate();
    float GetAmount() const;
    void SetPaymentStatus(const MyString&);
    MyString GetPaymentStatus() const;
    bool ComparePID(Patient* object);
    friend bool operator==(const int& other,const Bill& o);
    bool operator==(const int& other) const;
    Patient* GetPatient();
    Appointment* GetAppointment();
    friend ostream& operator<<(ostream&,const Bill&);
    ~Bill();
};

#endif