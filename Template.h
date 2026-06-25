#ifndef TEMPLATE
#define TEMPLATE

#include<iostream>
using namespace std;

template <typename Type>
class Storage
{
private:
    Type* data[100];//as the data will be pointers containing data
    int size;
    //static int count;
    
public:
    Storage();
    template <typename T>
    friend ostream& operator<<(ostream&,const Storage<T*>&);
    int operator++();//to increase size;
    int operator--();//to decrease size
    //T*& operator=(const Storage<T>&,const T*&);
    const Type& operator[](const int&) const;
    Type& operator[](const int&);
    Type*& GetAllData();
    int GetIndex(const int& ID) const;
    bool RemoveById(const int& ID); 
    int GetSize() const;
    void IncrimentSize();
    void DecrementSize();
    //static int GetCount();
    //static void IncreaseCount();
    //static void SetCount(const int& NewCount);
    int GetMaxSize() const;//this function will return the max + 1
    void ShiftData(int Start);
};

// template <typename Type>
// int Storage<Type>::count = 1;

template <typename Type>
Storage<Type>::Storage()
{
    size = 0;
}

template <typename Type>
ostream& operator<<(ostream& out,const Storage<Type>& s)
{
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
int Storage<Type>::operator++()
{
    size++;
}

template <typename Type>
int Storage<Type>::operator--()
{
    size--;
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

// template <typename Type>
// int Storage<Type>::GetCount()
// {
//     return count;
// }

// template <typename Type>
// void Storage<Type>::IncreaseCount()
// {
//     count++;
// }

// template <typename Type>
// void Storage<Type>::SetCount(const int& NewCount)
// {
//     count = NewCount;
// }

template <typename Type>
int Storage<Type>::GetMaxSize() const
{
    int max = 0;

    for(int i = 0;i < size;i++)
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
        if(id == data[i]->GetID())
        {
            delete data[i];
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
        data[j] = data[j + 1];
    }

    data[GetSize() - 1] = nullptr;
    DecrementSize();
}


#endif