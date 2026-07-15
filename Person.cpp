#include<iostream>
#include"Person.h"
#include"Name.h"
#include"Address.h"

using namespace std;

Person::Person(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& phoneNo,const MyString& pass):ID(id),name(fname,lname)
{
    Gender = gender;
    PhoneNo = phoneNo;
    Age = age;
    Password = pass;
}
Person::Person(const Person& other):ID(other.ID),name(other.name)
{
    Gender = other.Gender;
    PhoneNo = other.PhoneNo;
}

int Person::GetID() const
{
    return ID;
}

void Person::Display() const
{
    cout << endl;
    cout << "Person ID : " << ID << endl;
    name.Display();
    cout << endl;
}

MyString Person::GetFirstName() const
{
    return name.GetFirstName();
}

MyString Person::GetLastName() const
{
    return name.GetLastName();
}

MyString Person::GetName() const
{
    return name.GetName();
}

MyString Person::GetPhoneNo() const
{
    return PhoneNo;
}
void Person::SetPhoneNo(const MyString& phone)
{
    PhoneNo = phone;
}
MyString Person::GetGender() const
{
    return Gender;
}
MyString Person::GetPassword() const
{
    return Password;
}
void Person::SetGender(const MyString& gender)
{
    Gender = gender;
}
int Person::GetAge() const
{
    return Age;
}

Person::~Person()
{
    cout << "Person Deleted with ID : " << ID;
}