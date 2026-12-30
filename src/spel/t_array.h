// An array that the program allocates later. The name T_ARRAY is in its messages, and so is the
// path of the original header; the names of the members are ours.
#ifndef T_ARRAY_H
#define T_ARRAY_H

#include <string.h>

#include "dxdraw/initlib.h"

// The files that lie next to the original header (Object3d.cpp) were built with the checks.
#ifdef ARRAY_CHECKS
#define ARRAY_SOURCE ".\\array.hpp"
#else
#define ARRAY_SOURCE "..\\..\\Libs\\Win3DLib\\Include\\array.hpp"
#endif

// The next array starts 0x48 bytes on while this one ends at 0x46, so it is packed.
#pragma pack(push, 2)
template <class T>
class T_ARRAY
{
public:
    T_ARRAY(const char* name, const char* type)
    {
        m_state = 0;
        strncpy(m_name, name, sizeof(m_name));
        strncpy(m_type, type, sizeof(m_type));
        Init();
    }

    ~T_ARRAY() { Delete(); }

#ifdef ARRAY_CHECKS
    T& operator[](int index)
    {
        if (m_state == 0)
            FatalError(" %s(%d) : T_ARRAY::[] %s[%d] of type %s not initialized\n", ARRAY_SOURCE, 433, m_name, m_count,
                       m_type);
        if (index < 0 || index >= m_count)
            FatalError(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", ARRAY_SOURCE, 437, m_name,
                       index, m_count);
        if (m_used[index] == 0)
            FatalError(" %s(%d) : array element not registered %s[%d]\n", ARRAY_SOURCE, 441, m_name, index);
        return m_items[index];
    }

#else
    T& operator[](int index) { return m_items[index]; }

#endif

    void Init()
    {
        if (m_state != 0)
            Delete();
        m_items = 0;
        m_count = 0;
        m_free = 0;
        Log("T_ARRAY : init  %-16.16s %-16.16s[%d] (no alloc)\n", m_type, m_name, 0);
        m_used = 0;
        m_state = 0;
    }

    void Delete()
    {
        if (m_state == 1)
        {
            Log("T_ARRAY : deleting %-16.16s %-16.16s[%d]\n", m_type, m_name, m_count);
            delete[] m_items;
        }
        if (m_state != 0)
        {
            delete m_used;
            m_state = 0;
        }
        Log("  - done deleting T_ARRAY\n");
    }

    T* m_items;
    int m_count;
    int m_free;  // the item that was given out last
    int m_state; // 1 while the items are allocated
    char* m_used;
    char m_name[25];
    char m_type[25];
};
#pragma pack(pop)

#endif
