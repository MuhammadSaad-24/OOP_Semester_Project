#include"InvalidInputException.h"
#include<iostream>

using namespace std;

Invalidinput::Invalidinput(const MyString message) : Hospitalexception(message)
{
    
}

const MyString Invalidinput::what() const
{
    return Message;
}