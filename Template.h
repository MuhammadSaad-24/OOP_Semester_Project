#ifndef TEMPLATE
#define TEMPLATE

#include"SecurityLog.h"

#include<iostream>
using namespace std;

//class SecurityLog;

template <typename Type>
class Storage
{
private:

    Type** data;//the data will be pointers containing data
    int size;
    int capacity;
public:

    Storage();
    Storage(Storage<Type>&);
    void Add(Type*);//to add element
    void DeleteByIndex(const int& );//to delete a element 
    void DeleteById(const int& ID); 
    bool operator<(const int&);//to check size of array less than
    bool operator>(const int&);//to check size of array greater than 
    template <typename T>
    friend ostream& operator<<(ostream&,const Storage<T>&);//to output 
    template <typename T>
    friend bool operator<(const int&, const Storage<T>&);//to check size of array less than
    template <typename T>
    friend bool operator>(const int&, const Storage<T>&); //to check size of array greater than
    Storage<Type>& operator=(Storage<Type>&);
    int operator++();//to increase size;preincrement
    int operator--();//to decrease size;predecrement;
    int operator++(int);//to increase size;postincrement
    int operator--(int);//to decrease size;postdecrement
    Type* const& operator[](const int&) const;
    Type*& operator[](const int&);
    Type** GetAllData();
    int GetIndex(const int& ID) const;
    int GetSize() const;
    int GetMaxSize() const;//this function will return the max + 1
    void ShiftData(int Start);//it will shift data towards left by one unit
    void DeleteAll();//This Function Will do the work of Destructor as we want to delete an object only once;
    void RemoveAll();
    ~Storage();

};

template <typename Type>
Storage<Type>::Storage()
{
    size = 0;
    capacity = 100;
    //cout << size;
    data = new Type*[capacity];

    for(int i = 0; i < 100;i++)
        data[i] = nullptr;

}

template <typename Type>
Storage<Type>::Storage(Storage<Type>& other)
{
    size = other.size;

    for(int i = 0;i < other.size;i ++)
    {
        if(other.data != nullptr)
            data[i] = new Type(*other.data[i]);
    }
}

template <typename Type>
void Storage<Type>::Add(Type* another)
{
    if(size < capacity)
    {
        data[size] = another;
        size++;
    }

    else
    {
        cout << capacity << " limit exceded!!\n";

        Type** NewData = new Type*[size + 50];
        capacity = size + 50;

        for(int i = 0; i < size;i++)
        {
            NewData[i] = data[i];
        }

        NewData[size] = another;
        delete data;
        data = NewData;
        NewData = nullptr;
    }
    
}

template <typename Type>
void Storage<Type>::DeleteById(const int& id) //Delete by ID
{
    int Index = GetIndex(id);
    if(Index)
    {
        delete data[Index];
        ShiftData(Index);
    }
    else
    {
        cout << "ID Not Found to Delete\n";
    }
}

template <typename Type>
inline void Storage<Type>::DeleteByIndex(const int& Index)//Delete by Index
{    
    if(Index)
    {
        delete data[Index];
        ShiftData(Index);
    }
    else
    {
        cout << "Index Not Found to Delete\n";
    }
}
    
template <typename Type>
ostream& operator<<(ostream& out,const Storage<Type>& s)
{
    for (int i = 0; i < s.size; i++)
    {
        out << *s.data[i]; 
    }

    return out;
}

template <typename Type>
bool operator<(const int& num, const Storage<Type>& other)
{
    return num < other.size;
}

template <typename Type>
bool operator>(const int& num, const Storage<Type>& other)
{
    return num > other.size;
}

template <typename Type>
bool Storage<Type>::operator<(const int& num)
{
    return num < size;
}

template <typename Type>
bool Storage<Type>::operator>(const int& num)
{
    return num > size;
}

template <typename Type>
Storage<Type>& Storage<Type>::operator=(Storage<Type>& other)
{
    if(this == &other)
        return *this;

    for(int i = 0;i < size;i++)
    {
        if(data[i] != nullptr)
            delete data[i];
    }

    size = other.size;

    for(int i = 0;i < other.size;i ++)
    {
        if(other.data != nullptr)
            data[i] = new Type(other.data[i]);
    }

    return *this;
}

template <typename Type>
int Storage<Type>::GetSize() const
{
    return size;
}

template <typename Type>
int Storage<Type>::operator++()
{
    size++;

    return size;
}

template <typename Type>
int Storage<Type>::operator--()
{
    size--;

    return size;
}

template <typename Type>
int Storage<Type>::operator++(int)
{
    int s = size;
    size++;

    return s;
}

template <typename Type>
int Storage<Type>::operator--(int)
{
    int s = size;
    size--;

    return s;
}

template <typename Type>
Type* const& Storage<Type>::operator[](const int& index) const
{
    return data[index];
}

template <typename Type>
Type*& Storage<Type>::operator[](const int& index)
{
    return data[index];
}

template <typename Type>
Type** Storage<Type>::GetAllData()
{
    return data;
}

template <typename Type>
int Storage<Type>::GetMaxSize() const
{
    int max = 0;

    for(int i = 0; i < size ; i++)
    {
        if(max < data[i]->GetID())
        {
            max = data[i]->GetID();
        }
    }

    return max + 1;
}

template <typename Type>
int Storage<Type>::GetIndex(const int& ID) const
{
    for (int i = 0; i < size; i++)
    {
        if(*data[i] == ID)
        {
            return i;
        }
    }

    return -1;
}

template < >

inline int Storage<SecurityLog>::GetIndex(const int& ID) const
{
    for (int i = 0; i < size; i++)
    {
        if(data[i]->GetUserID() == ID)
        {
            return i;
        }
    }

    return -1;
}

template <typename Type>
void Storage<Type>::ShiftData(int start)
{
    for ( int j = start; j < size - 1; j++)
    {
        data[j] = data[j + 1];
    }

    data[size - 1] = nullptr;
    size--;
}

template <typename Type>
void Storage<Type>::RemoveAll()
{
    for(int i = 0;i < size;i++)
    {
        if(data[i] != nullptr)
            data[i] = nullptr;
    }
}

template <typename Type>
void Storage<Type>::DeleteAll()
{
    for(int i = 0;i < size;i++)
    {
        if(data[i] != nullptr)
        {
            delete data[i];
            data[i] = nullptr;        
        }
    }

}

template <typename Type>
Storage<Type>::~Storage()
{
    for(int i = 0;i < size && data[i] != nullptr;i++)
    {
       data[i] = nullptr;    
    }

    delete data;
    data = nullptr;
}

#endif