#ifndef TEMPLATE
#define TEMPLATE

#include<iostream>
using namespace std;

template <typename Type>
class Storage
{
private:
    Type data[100];
    int size;
    static int count;
    
public:
    Storage();
    template <typename T>
    friend ostream& operator<<(ostream&,const Storage<T*>&);
    const Type& operator[](const int&) const;
    Type& operator[](const int&);
    Type*& GetAllData();
    int GetIndex(const int& ID) const;
    bool RemoveById(const int& ID); 
    int GetSize() const;
    void IncrimentSize();
    void DecrementSize();
    static int GetCount();
    static void IncreaseCount();
    static void SetCount(const int& NewCount);
    void ShiftData(int Start);
};

#include"Template.tpp"

#endif