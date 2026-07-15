#ifndef PERSON
#define PERSON

#include"Name.h"
#include"Address.h"
#include"MyString.h"


class Person
{
protected:
    const int ID;
    Name name;
    int Age;
    MyString Gender;
    MyString PhoneNo;
    MyString Password;
public:
    Person(const int& id,const MyString& fname,const MyString& lname,const int& age,const MyString& gender,const MyString& phoneno,const MyString& pass);
    Person(const Person&);
    int GetID() const;
    virtual void Display() const = 0;
    virtual bool login(const MyString& password) = 0;
    MyString GetFirstName() const;
    MyString GetLastName() const;
    MyString GetName() const;
    MyString GetPhoneNo() const;
    MyString GetGender() const;
    MyString GetPassword() const;
    int GetAge() const;
    void SetPhoneNo(const MyString&);
    void SetGender(const MyString&);
    virtual ~Person();
};

#endif