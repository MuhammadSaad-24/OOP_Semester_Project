#ifndef NAME
#define NAME

#include<iostream>
#include"MyString.h"
using namespace std;

class Name
{
private:
    MyString FirstName;
    MyString LastName;    
public:
    Name(const MyString& f,const MyString& l);
    Name(const Name&);
    MyString GetName() const;
    MyString GetFirstName() const;
    MyString GetLastName() const;
    void SetFirstName(const MyString&);
    void SetLastName(const MyString&);
    void Display() const;
};

#endif