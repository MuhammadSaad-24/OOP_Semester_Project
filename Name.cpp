#include<iostream>
#include"Name.h"
using namespace std;

Name::Name(const MyString& f,const MyString& l)//constructor for setting name
{
    FirstName = f;
    LastName = l;
}

MyString Name::GetFirstName() const
{
    return FirstName;
}

void Name::SetFirstName(const MyString& fn)
{
    FirstName = fn;
}
void Name::SetLastName(const MyString& ln)
{
    LastName = ln;
}
MyString Name::GetLastName() const
{
    return LastName;
}

void Name::Display() const //displaying Name
{
    cout << "Name : " << FirstName << ' ' << LastName << endl;
}
MyString Name::GetName() const
{
    return FirstName + " " + LastName;
}

Name::Name(const Name& other) //copy constructor
{
    FirstName = other.FirstName;
    LastName = other.LastName;
}