#ifndef VALIDATOR
#define VALIDATOR

#include"HospitalException.h"
#include"InvalidInputException.h"
#include"Template.h"

class Validator
{
public:
    template <typename Type>
    static bool ValidateIDinData(const int& id,const Storage<Type*>& origin)
    {
        for (int i = 0; i < origin.GetSize(); i++)
        {
            if (id == origin[i]->GetID())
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
    static bool ValidateFile(const char*);
    static bool ValidateDate(const int&,const int&,const int&);
    static bool ValidateTime(const int&,const int&);
    static bool ValidatePassword(const string);
    static bool ValidateContact(const string);
    static bool ValidateToLowerString(const char* specialization,const char* DocSpecialization);
};

#endif  