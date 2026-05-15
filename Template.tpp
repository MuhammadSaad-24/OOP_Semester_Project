#include<iostream>
#include"Template.h"

using namespace std;

// template <typename Type>
// class Storage;

template <typename Type>
int Storage<Type>::count = 1;

template <typename Type>
Storage<Type>::Storage()
{
    size = 0;
}

template <typename Type>
ostream& operator<<(ostream& out,const Storage<Type*>& s)
{
    out << s.count << endl;

    for (int i = 0; i < s.size; i++)
    {
        out << *s.data[i] << endl; 
    }

    return out;
}

template <typename Type>
int Storage<Type>::GetSize() const
{
    return size;
}

template <typename Type>
void Storage<Type>::IncrimentSize()
{
    size++;
}

template <typename Type>
const Type& Storage<Type>::operator[](const int& index) const
{
    return data[index];
}

template <typename Type>
Type& Storage<Type>::operator[](const int& index)
{
    return data[index];
}

template <typename Type>
Type*& Storage<Type>::GetAllData()
{
    return data;
}
template <typename Type>
void Storage<Type>::DecrementSize()
{
    size--;
}

template <typename Type>
int Storage<Type>::GetCount()
{
    return count;
}

template <typename Type>
void Storage<Type>::IncreaseCount()
{
    count++;
}

template <typename Type>
void Storage<Type>::SetCount(const int& NewCount)
{
    count = NewCount;
}

template <typename Type>
int Storage<Type>::GetIndex(const int& ID) const
{
    for (int i = 0; i < GetSize(); i++)
    {
        if(data[i]->GetID() == ID)
        {
            return i;
        }
    }

    return -1;
}
template <typename Type>
bool Storage<Type>::RemoveById(const int& id)
{
    for (int i = 0; i < GetSize(); i++)
    {
        if(id == (*this)[i]->GetID())
        {
            delete (*this)[i];
            ShiftData(i);
            return 1;
        }
    }
    
    return 0;
}

template <typename Type>
void Storage<Type>::ShiftData(int start)
{
    for ( int j = start; j < GetSize() - 1; j++)
    {
        (*this)[j] = (*this)[j + 1];
    }

    (*this)[GetSize() - 1] = nullptr;
    DecrementSize();
}