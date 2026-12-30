// The police radio. Original file: RED\Game\prog\ai_radio.cpp. The functions before 0x00410da0
// and from 0x00411220 on have no message with its name, but they lie between its start-up functions
// and those of ai_wmap.cpp. The names are ours.
#include <stdlib.h>
#include <windows.h>

#include "ai_radio.h"

// GLOBAL: SPEL 0x00516ae0
CopRadio g_copRadio;

// FUNCTION: SPEL 0x00410b80
CopRadio::CopRadio()
{
    m_place = 0;
    m_sample = 0;
    m_state = 0;
    m_message = 0;
}

// FUNCTION: SPEL 0x00410c80
CopRadio::~CopRadio()
{
    m_sample = 0;
    m_state = 0;
}

// FUNCTION: SPEL 0x00410d70
int CopRadio::GetPlace()
{
    return m_place;
}

// FUNCTION: SPEL 0x00410d80
void CopRadio::SetPlace(int trigger)
{
    int place = FindPlace(trigger);
    if (place != -1)
        m_place = place;
}

// The place that a trigger in the road belongs to, or -1.
// FUNCTION: SPEL 0x00411190
int CopRadio::FindPlace(int trigger)
{
    switch (trigger)
    {
    case 48:
        return 0;
    case 49:
        return 1;
    case 50:
        return 2;
    case 51:
        return 3;
    case 52:
        return 4;
    case 53:
        return 5;
    case 54:
        return 6;
    case 55:
        return 7;
    case 56:
        return 8;
    case 57:
        return 9;
    }
    return -1;
}

// FUNCTION: SPEL 0x00412860
SampleList::SampleList()
{
    m_size = 0;
    m_count = 0;
    m_current = 0;
    m_samples = 0;
}

// FUNCTION: SPEL 0x00412870
SampleList::~SampleList()
{
    if (m_samples)
        delete[] m_samples;
    m_size = 0;
    m_count = 0;
    m_current = 0;
}

// FUNCTION: SPEL 0x004128a0
bool SampleList::Add(int sample)
{
    if (m_count == m_size)
        return false;
    if (sample == -1)
        return false;
    m_samples[m_count] = sample;
    m_count++;
    return true;
}

// FUNCTION: SPEL 0x004128d0
bool SampleList::Set(int index, int sample)
{
    if (sample == -1 || index < 0 || index >= m_size)
        return false;
    if (!IsLoaded(index))
    {
        m_samples[index] = sample;
        m_count++;
    }
    return true;
}

// FUNCTION: SPEL 0x00412940
bool SampleList::Next(int* sample)
{
    if (m_count <= 0)
    {
        m_current = -1;
        return false;
    }
    m_current = (m_current + 1) % m_count;
    if (m_current < 0)
        return false;
    int next = m_samples[m_current];
    if (next < 0)
        return false;
    *sample = next;
    return true;
}

// FUNCTION: SPEL 0x00412990
bool SampleList::Create(int size)
{
    if (size == 0)
        return false;
    if (m_samples)
        delete[] m_samples;
    m_samples = new int[size];
    if (!m_samples)
        return false;
    m_size = size;
    for (int i = 0; i < m_size; i++)
        m_samples[i] = -1;
    m_current = rand() % m_size;
    return true;
}
