// The sounds that can be played at a place in the world. The names are ours.
#ifndef CSSLIST_H
#define CSSLIST_H

#include "csndsrc.h"

class CSndSourceList
{
public:
    CSndSourceList();
    ~CSndSourceList();
    void Init(CSndEngine* engine, int maximum);
    void Exit();
    CSndSource* Get(int index);
    int Add(const CSndType& type);
    int Add(const char* name);
    int Add(int type);

    CSndEngine* GetEngine()
    {
        Check(m_engine != 0, "%s (%d) Sound source list not initted. Missing sound engine attachment!",
              ".\\csslist.h", 100);
        return m_engine;
    }

    CSndSource** m_sources;
    int m_count;
    int m_maximum;
    CSndEngine* m_engine;
};

#endif
