#include<iostream>
#include"Validator.h"

using namespace std;

bool Validator::ValidateToLowerString(const char* input,const char* orignal)
{
    int i = 0,j = 0;
    while(input[i] != '\0') i++;
    while (orignal[j] != '\0') j++;
    
    if(i != j)
        return 0;

    for (int i = 0; input[i] != '\0'; i++)
    {
        char c = input[i];
        char a = orignal[i];

        if(c >= 'A' && c <= 'Z')
            c += 32;
        
        if(a >= 'A' && a <= 'Z')
            a += 32;
        
        if(a != c)
            return 0;
        
    }
    
    return 1;
}

bool Validator::ValidatePassword(const string userinput)
{
    int usersize = 0;
    
    while (userinput[usersize] != '\0')
    {
        if(userinput[usersize] == ' ')
        {
            throw Invalidinput("Spaces in Password are Not Allowed ! ");
            return 0;
        }    
        
        usersize++;

    }

    if(usersize >= 6)
        return 1;
    else
        return 0;
}

bool Validator::ValidateContact(const string userinput)
{
    int usersize = 0;
    
    while (userinput[usersize] != '\0')
    {
        try
        {
            if(userinput[usersize] < '0' || userinput[usersize] > '9')
                throw Invalidinput("Use Only Digits ! ");

        }
        catch(Hospitalexception& a)
        {
            cout << a.what();
            return 0;
        }
        usersize++;

    }

    if(usersize >= 11)
        return 1;
    else
        return 0;
}

bool Validator::ValidateDate(const int& dat,const int& mon,const int& year)
{
    if (dat < 1 || dat > 30 || mon < 1 || mon > 12 || year < 2026)
        return 0;
    else
        return 1;
}

bool Validator::ValidateTime(const int& hour,const int& min)
{
    if (hour < 0 || hour > 23 || min < 0 || min > 59)
        return 0;
    else
        return 1;
}