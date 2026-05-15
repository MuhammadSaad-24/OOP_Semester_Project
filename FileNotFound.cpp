#include"FileNotFound.h"
#include<iostream>

using namespace std;

Filenotfound::Filenotfound(const char* filename) : Hospitalexception("")
{
    char temp[20] = " File Not Found !!";
    int start = 0;

    for (int i = 0; filename[i] != '\0'; i++)
    {
        Message[i] = filename[i];
        if (filename[i + 1] == '\0')
        {
            start = i + 1;
        }
    }
    for (int i = 0; temp[i] != '\0'; i++,start++)
    {
        Message[start] = temp[i];
    }

    Message[start] = '\0';

}