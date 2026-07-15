#ifndef MYSTRING
#define MYSTRING

#include<iostream>
using namespace std;

class MyString
{
private:
    char* Data;
    int size;
public:
    MyString();
    MyString(const char*);
    MyString(char*&&);
    MyString(const MyString&);
    MyString(string&&);
    MyString(string&);
    int GetSize() const;
    static int MyStrlen(const char* str);
    char* GetString() const;
    MyString& operator=(const MyString&);
    MyString& operator=(const char*);
    MyString& operator=(MyString&&);
    MyString& operator=(string&);
    friend ostream& operator<<(ostream&,const MyString&);
    friend istream& operator>>(istream&, MyString&);
    bool operator==(const MyString&);
    friend bool operator==(MyString&,const char*);
    bool operator!=(const MyString&);
    friend bool operator!=(MyString&,const char*);
    char& operator[](const int&);
    char operator[](const int&) const;
    friend MyString operator+(const char* , const MyString&);
    MyString operator+(const char*);
    friend MyString operator+(const MyString&, const MyString&);
    MyString operator+(const MyString&);
    MyString operator+=(const char*);
    MyString operator+=(const MyString&);
    operator string() const;
    int ConverttoInteger();
    float ConvertToFloat();
    ~MyString();
};
#endif