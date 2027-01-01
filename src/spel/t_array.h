// An array that the program allocates later. The name T_ARRAY is in its messages, and so is the
// path of the original header; the names of the members are ours.
#ifndef T_ARRAY_H
#define T_ARRAY_H

#include <string.h>

#include "dxdraw/initlib.h"

// The files that lie next to the original headers (Object3d.cpp) were built with the checks.
#ifdef ARRAY_CHECKS
#define DX3D_DIRECTORY ".\\"
#else
#define DX3D_DIRECTORY "..\\..\\Libs\\Win3DLib\\Include\\"
#endif

#define ARRAY_SOURCE DX3D_DIRECTORY "array.hpp"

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

    T_ARRAY(const char* name, const char* type, int count)
    {
        m_state = 0;
        strncpy(m_name, name, sizeof(m_name));
        strncpy(m_type, type, sizeof(m_type));
        Allocate(count);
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

    // The same as the operator [], but other lines are in the messages.
    T& operator()(int index)
    {
        if (m_state == 0)
            FatalError(" %s(%d) : T_ARRAY::[] %s[%d] of type %s not initialized\n", ARRAY_SOURCE, 452, m_name, m_count,
                       m_type);
        if (index < 0 || index >= m_count)
            FatalError(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", ARRAY_SOURCE, 456, m_name,
                       index, m_count);
        if (m_used[index] == 0)
            FatalError(" %s(%d) : array element not registered %s[%d]\n", ARRAY_SOURCE, 460, m_name, index);
        return m_items[index];
    }

    void Free(int index)
    {
        if (m_state == 0)
            FatalError(" %s(%d) : T_ARRAY::free %s[%d] of type %s not initialized\n", ARRAY_SOURCE, 215, m_name,
                       m_count, m_type);
        if (index < 0 || index >= m_count)
            FatalError(" %s(%d) : T_ARRAY::free illegal index %d, array %s[%d] of type %s\n", ARRAY_SOURCE, 219, index,
                       m_name, m_count, m_type);
        m_used[index] = 0;
    }

    // The item, after the checks. The messages have the file and the line of the caller.
    T& GetData(int index, const char* file, int line)
    {
        if (m_state == 0)
            FatalError(" %s(%d) : T_ARRAY::get_data %s[%d] of type %s not initialized\n", file, line, m_name, m_count,
                       m_type);
        if (index < 0 || index >= m_count)
            FatalError(" %s(%d) : out of boundaries %s[%d] while definition is [0..%d]\n", file, line, m_name, index,
                       m_count);
        if (m_used[index] == 0)
            FatalError(" %s(%d) : array element not registered %s[%d]\n", file, line, m_name, index);
        return m_items[index];
    }
#else
    T& operator[](int index) { return m_items[index]; }

    T& GetData(int index, const char*, int) { return m_items[index]; }

    void Free(int index) { m_used[index] = 0; }
#endif

    void Init()
    {
        if (m_state != 0)
            Delete();
        m_items = 0;
        m_count = 0;
        m_free = 0;
        Log("T_ARRAY : init  %-16.16s %-16.16s[%d] (no alloc)\n", m_type, m_name, m_count);
        m_used = 0;
        m_state = 0;
    }

    void Allocate(int count)
    {
        if (m_state != 0)
            Delete();
        if (count < 0)
            FatalError(" %s(%d) : T_ARRAY(construction) illegal array size %s %s[0..%d]\n", ARRAY_SOURCE, 263,
                       m_type, m_name, count);
        m_items = new T[count];
        m_count = count;
        m_free = 0;
        m_used = new char[count];
        Log("T_ARRAY : alloc %-16.16s %-16.16s[%d] ok\n", m_type, m_name, m_count);
        m_state = 1;
        for (int i = 0; i < count; i++)
            m_used[i] = 0;
    }

    // The same, with all items in use right away.
    void AllocateUsed(int count)
    {
        if (m_state != 0)
            Delete();
        if (count < 0)
            FatalError(" %s(%d) : T_ARRAY(construction) illegal array size %s %s[0..%d]\n", ARRAY_SOURCE, 263,
                       m_type, m_name, count);
        m_items = new T[count];
        m_count = count;
        m_free = 0;
        m_used = new char[count];
        Log("T_ARRAY : alloc %-16.16s %-16.16s[%d] ok\n", m_type, m_name, m_count);
        m_state = 1;
        for (int i = 0; i < count; i++)
            m_used[i] = 1;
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

    // Takes a free item. It looks from the last one that was given out.
    int New()
    {
        if (m_state == 0)
            FatalError(" %s(%d) : T_ARRAY::get_new %s[%d] of type %s not initialized\n", ARRAY_SOURCE, 185, m_name,
                       m_count, m_type);
        int i;
        for (i = m_free; i < m_count; i++)
        {
            if (!m_used[i])
            {
                m_used[i] = 1;
                m_free = i;
                return i;
            }
        }
        for (i = 0; i < m_free; i++)
        {
            if (!m_used[i])
            {
                m_used[i] = 1;
                m_free = i;
                return i;
            }
        }
        FatalError(" %s(%d) : T_ARRAY::new array %s[0..%d] of type %s : not enough elements\n", ARRAY_SOURCE, 206,
                   m_name, m_count, m_type);
        return -1;
    }

    void FreeAll()
    {
        if (m_state == 0)
            FatalError(" %s(%d) : T_ARRAY::free_all %s[%d] of type %s not initialized\n", ARRAY_SOURCE, 230, m_name,
                       m_count, m_type);
        for (int i = 0; i < m_count; i++)
            m_used[i] = 0;
        m_free = 0;
    }

    char IsUsed(int index)
    {
        if (index < 0 || index >= m_count)
            FatalError(" %s(%d) : T_ARRAY::get_used : illegal index %d, array %s[%d] of type %s\n", ARRAY_SOURCE, 67,
                       index, m_name, m_count, m_type);
        return m_used[index];
    }

    // The last item that is in use, or -1.
    int GetLast()
    {
        int last = -1;
        for (int i = 0; i < m_count; i++)
            if (m_used[i] == 1)
                last = i;
        return last;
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
