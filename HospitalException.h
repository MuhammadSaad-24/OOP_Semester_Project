#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H

class Hospitalexception
{
protected:
    char Message[200];
public:
    Hospitalexception();
    Hospitalexception(const char*);
    virtual const char* what() const;
};

#endif