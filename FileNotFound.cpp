#include"FileNotFound.h"
#include<iostream>

using namespace std;

Filenotfound::Filenotfound(const MyString filename) : Hospitalexception("")
{
    Message = filename + " File Not Found !!";
}

const MyString Filenotfound::what() const
{
    return Message;
}