// The types of sounds. The names are ours.
#ifndef CSTLIST_H
#define CSTLIST_H

#include "csndtype.h"

class CSndTypeList
{
public:
    CSndTypeList();
    ~CSndTypeList();
    void Init(int maximum);
    void Exit();
    int FindIndex(const char* name);
    CSndType& Get(int index);
    CSndType& Get(const char* name);
    void Add(const CSndType& type);

    CSndType* m_types;
    int m_count;
    int m_maximum;
};

#endif
