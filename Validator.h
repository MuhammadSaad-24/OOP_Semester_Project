#ifndef VALIDATOR
#define VALIDATOR

#include<SFML/Graphics.hpp>
#include"HospitalException.h"
#include"InvalidInputException.h"
#include"Date.h"
#include"Template.h"
#include"MyString.h"

#include<iostream>
#include<fstream>
using namespace std;
using namespace sf;

class Validator
{
public:

    template <typename Type>
    static bool ValidateIDinData(const int& id,const Storage<Type>& data)
    {
        for (int i = 0; i < data.GetSize(); i++)
        {
            if (id == data[i]->GetID())
            {
                return 1;
            }
        }

        return 0;
    }

    template <typename Type>
    static bool ValidatePositiveNumber(const Type& number)
    {
        if(number >= 0)
            return 1;
        else
            return 0;
    }

    static bool ValidateFile(const fstream&);
    static bool ValidateFont(Font&);
    static bool ValidateDate(const Day&);
    static bool ValidateTime(const int&,const int&);
    static bool ValidateAppointemntTime(const int& ,const int&);
    static bool ValidatePassword(const MyString);
    static bool ValidateContact(const MyString);
    static bool ValidateToLowerString(const MyString& specialization,const MyString& DocSpecialization);
};

#endif  