// The types of sounds. The names are ours.
#ifndef CSTLIST_H
#define CSTLIST_H

#include "csndtype.h"

class CSndTypeList
{
public:
    CSndTypeList();
    ~CSndTypeList();

    CSndType* m_types;
    int m_count;
    int m_maximum;
};

#endif
