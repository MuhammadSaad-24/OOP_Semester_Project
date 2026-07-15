#include"MyString.h"

#include<iostream>
#include<cstring>
using namespace std;

MyString::MyString()
{
    Data = nullptr;
    Data = new char[1];
    Data[0] = '\0';
    size = 0;
}

MyString::MyString(const char* other)
{
    int length = MyStrlen(other);
    Data = nullptr;
    Data = new char[length + 1];

    for ( size = 0; other[size] != '\0'; size++)
    {
        Data[size] = other[size];
    }
    Data[size] = '\0';
}

MyString::MyString(char*&& other)
{
    int length = MyStrlen(other);
    
    Data = nullptr;

    Data = new char[length + 1];
    
    for ( size = 0; other[size] != '\0'; size++)
    {
        Data[size] = other[size];
    }
    Data[size] = '\0';

}

MyString::MyString(const MyString& other) 
{
    
    int length = MyStrlen(other.Data);
    Data = new char[length + 1];

    for ( size = 0; other.Data[size] != '\0'; size++)
    {
        Data[size] = other.Data[size];
    }

    Data[size] = '\0';

    
}
MyString::MyString(string&& other)
{
    int length = other.length();
    Data = new char[length + 1];

    for ( size = 0; size < length; size++)
    {
        Data[size] = other[size];
    }
    
    Data[size] = '\0';
}

MyString::MyString(string& other)
{
    int length = other.length();
    Data = new char[length + 1];

    for ( size = 0; size < length; size++)
    {
        Data[size] = other[size];
    }
    
    Data[size] = '\0';
}
int MyString::GetSize() const
{
    return size;
}

MyString& MyString::operator=(const MyString& other)
{
    if (this == &other)
    {
        return *this;
    }
    if(Data != nullptr)
        delete[] Data;
    
    int length = MyStrlen(other.Data);
    Data = new char[length + 1];

    for ( size = 0; other.Data[size] != '\0'; size++)
    {
        Data[size] = other.Data[size];
    }

    Data[size] = '\0';

    return *this;
}

MyString& MyString::operator=(const char* other)
{
    if(Data != nullptr)
        delete[] Data;

    int length = MyStrlen(other);
    Data = new char[length + 1];

    for ( size = 0; other[size] != '\0'; size++)
    {
        Data[size] = other[size];
    }
    
    Data[size] = '\0';

    return *this;
}

MyString& MyString::operator=(MyString&& other)
{
    if (this == &other)
    {
        return *this;
    }
    if(Data != nullptr)
        delete[] Data;
    
    int length = MyStrlen(other.Data);
    Data = new char[length + 1];

    for ( size = 0; other.Data[size] != '\0'; size++)
    {
        Data[size] = other.Data[size];
    }

    Data[size] = '\0';

    delete[] other.Data;
    other.size = 0;
    other.Data = new char[1];
    other.Data[0] = '\0';
    return *this;
}
MyString& MyString::operator=(string& other)
{
    if(Data != nullptr)
        delete[] Data;

    int length = other.length();
    Data = new char[length + 1];

    for ( size = 0; size < length; size++)
    {
        Data[size] = other[size];
    }
    
    Data[size] = '\0';

    return *this;
}
ostream& operator<<(ostream& out,const MyString& sentence)
{
    for (int i = 0; i < sentence.size; i++)
    {
        out << sentence[i];
    }
    
    return out;
}
istream& operator>>(istream& in, MyString& sentence)
{
    sentence.size = 0;
    char buffer[200];
    in.getline(buffer,200);

    int length = sentence.MyStrlen(buffer);
    sentence.Data = new char[length + 1];

    for ( sentence.size = 0; buffer[sentence.size] != '\0'; sentence.size++)
    {
        sentence.Data[sentence.size] = buffer[sentence.size];
    }

    sentence.Data[sentence.size] = '\0';
    
    return in;
}
MyString operator+(const MyString& myStr1, const MyString& myStr2)
{
    int str1Length = myStr1.GetSize();
    int str2Length = myStr2.GetSize();
    MyString result;

    result.Data = new char[str1Length + str2Length + 1];

    for (int i = 0; i < str1Length; i++)
    {
        result.Data[i] = myStr1[i];
    }

    for (int i = 0; i < str2Length; i++)
    {
        result.Data[str1Length + i] = myStr2[i];
    }

    result.Data[str1Length + str2Length] = '\0';
    result.size = str1Length + str2Length;

    return result;
}
bool MyString::operator==(const MyString& other)
{
    if (size != other.size)
    {
        return 0;
    }

    for (int i = 0; i < size; i++)
    {
        if (Data[i] != other[i])
        {
            return 0;
        }
    }
    
    return 1;
}

bool operator==(MyString& Mystring, const char* other)
{
    int othersize = Mystring.MyStrlen(other);
    
    if (Mystring.size != othersize)
    {
        return 0;
    }

    for (int i = 0; i < Mystring.size; i++)
    {
        if (Mystring.Data[i] != other[i])
        {
            return 0;
        }
    }
    
    return 1;
}
bool MyString::operator!=(const MyString& other)
{
    if (size != other.size)
    {
        return 1;
    }

    for (int i = 0; i < size; i++)
    {
        if (Data[i] != other[i])
        {
            return 1;
        }
    }
    
    return 0;
}
bool operator!=(MyString& Mystring, const char* other)
{
    int othersize = Mystring.MyStrlen(other);
    
    if (Mystring.size != othersize)
    {
        return 1;
    }

    for (int i = 0; i < Mystring.size; i++)
    {
        if (Mystring.Data[i] != other[i])
        {
            return 1;
        }
    }
    
    return 0;
}

char& MyString::operator[](const int& index)
{
    return Data[index];
}

char MyString::operator[](const int& index) const
{
    return Data[index];
}

int MyString::ConverttoInteger()
{
    int number = 0;
    int index = 0;

    for (int i = 0; Data[i] != '\0'; i++)
    {
        index = Data[i] - '0';
        number = number * 10 + index; 
    }
    
    return number;
}

float MyString::ConvertToFloat()
{
    float number = 0.0f;
    int index = 0;
    int i;
    for (i = 0; Data[i] != '\0' && Data[i] != '.'; i++)
    {
        index = Data[i] - '0';
        number = number * 10 + index; 
    }

    if(Data[i] == '.')
    {
        int divisor = 10;
        i++;

        for ( i; Data[i] != '\0'; i++)
        {
            index = Data[i] - '0';
            number += (float)index / divisor;
            divisor *= 10;    
        }
        
    }
    
    return number;
}

int MyString::MyStrlen(const char* str)
{
    int length = 0;
    while (str[length] != '\0')
    {
        length++;
    }

    return length;
}
MyString operator+(const char* str, const MyString& myStr)
{
    int strLength = MyString::MyStrlen(str);
    int myStrLength = myStr.GetSize();
    MyString result;

    result.Data = new char[strLength + myStrLength + 1];

    for (int i = 0; i < strLength; i++)
    {
        result.Data[i] = str[i];
    }

    for (int i = 0; i < myStrLength; i++)
    {
        result.Data[strLength + i] = myStr[i];
    }

    result.Data[strLength + myStrLength] = '\0';
    result.size = strLength + myStrLength;

    return result;
}
MyString MyString::operator+(const char* str)
{
    int strLength = MyStrlen(str);
    int myStrLength = GetSize();
    MyString result;

    result.Data = new char[strLength + myStrLength + 1];

    for (int i = 0; i < myStrLength; i++)
    {
        result.Data[i] = Data[i];
    }

    for (int i = 0; i < strLength; i++)
    {
        result.Data[myStrLength + i] = str[i];
    }

    result.Data[strLength + myStrLength] = '\0';
    result.size = strLength + myStrLength;

    return result;
}
MyString MyString::operator+(const MyString& other)
{
    int otherLength = other.GetSize();
    int myStrLength = GetSize();
    MyString result;

    result.Data = new char[otherLength + myStrLength + 1];

    for (int i = 0; i < myStrLength; i++)
    {
        result.Data[i] = (*this)[i];
    }

    for (int i = 0; i < otherLength; i++)
    {
        result.Data[myStrLength + i] = other[i];
    }

    result.Data[otherLength + myStrLength] = '\0';
    result.size = otherLength + myStrLength;

    return result;
}

MyString MyString::operator+=(const char* other)
{
    *this = *this + other;
    return *this;
}

MyString MyString::operator+=(const MyString& other)
{
    *this = *this + other;
    return *this;
}

MyString::operator string() const
{
    return string(Data);
}

char* MyString::GetString() const
{
    return Data;
}
MyString::~MyString()
{
    if(Data != nullptr)
    {
        delete[] Data;
        Data = nullptr;
    }
}