// The sounds that can be played at a place in the world. The names are ours.
#ifndef CSSLIST_H
#define CSSLIST_H

#include "csndsrc.h"

class CSndSourceList
{
public:
    CSndSourceList();
    ~CSndSourceList();

    CSndSource** m_sources;
    int m_count;
    int m_maximum;
    CSndEngine* m_engine;
};

#endif
