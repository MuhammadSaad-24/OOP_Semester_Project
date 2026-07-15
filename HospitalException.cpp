#include"HospitalException.h"
#include<iostream>

using namespace std;

Hospitalexception::Hospitalexception(const MyString message)
{
    Message = message;
}

const MyString Hospitalexception::what() const
{
    return Message;
}