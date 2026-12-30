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
