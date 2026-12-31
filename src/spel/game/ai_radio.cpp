// The police radio. Original file: RED\Game\prog\ai_radio.cpp. The functions before 0x00410da0
// and from 0x00411220 on have no message with its name, but they lie between its start-up functions
// and those of ai_wmap.cpp. The names are ours.
#include <string>

#include <stdlib.h>
#include <windows.h>

#include "../davisupportlib/format.h"
#include "ai.h"
#include "ai_radio.h"
#include "gm_body.h"
#include "plr_car.h"
#include "snd_main.h"

int FileExists(const char* name);                          // 0x004937e0

// GLOBAL: SPEL 0x004f2b34
const char* g_collisionType = "RAC%dC%d";

// GLOBAL: SPEL 0x004f2b38
const char* g_passingType = "RAC%dP%d";

// GLOBAL: SPEL 0x004f2b3c
const char* g_collisionFile = "RAC%dC%d.WAV";

// GLOBAL: SPEL 0x004f2b40
const char* g_passingFile = "RAC%dP%d.WAV";

// GLOBAL: SPEL 0x004f2b44
const char* g_defaultCollision = "RACER_COLLISION";

// GLOBAL: SPEL 0x004f2b48
const char* g_defaultPassing = "POSITION_SWITCH";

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

// FUNCTION: SPEL 0x00411b30
int CopRadio::LoadCollision(int racer, int index)
{
    CSndType type;
    std::string name;
    std::string filename;

    type = g_sndEngine.m_types.Get(g_defaultCollision);
    name = FormatString(g_collisionType, racer, index);
    filename = FormatString(g_collisionFile, racer, index);
    if (!FileExists(filename.c_str()))
        return -1;
    type.SetName(name);
    type.SetFilename(filename);
    g_sndEngine.m_types.Add(type);
    if (!m_collisions[racer].Add(g_sndEngine.m_sources.Add(name.c_str())))
        return -1;
    return 0;
}

// FUNCTION: SPEL 0x00411e70
int CopRadio::LoadPassing(int racer, int index)
{
    CSndType type;
    std::string name;
    std::string filename;

    type = g_sndEngine.m_types.Get(g_defaultPassing);
    name = FormatString(g_passingType, racer, index);
    filename = FormatString(g_passingFile, racer, index);
    if (!FileExists(filename.c_str()))
        return -1;
    type.SetName(name);
    type.SetFilename(filename);
    g_sndEngine.m_types.Add(type);
    if (!m_passings[racer].Add(g_sndEngine.m_sources.Add(name.c_str())))
        return -1;
    return 0;
}

// FUNCTION: SPEL 0x00412230
void CopRadio::Say(int message, int object)
{
    int record;

    if (m_message == 0)
    {
        m_object = object;
        m_message = message;
    }
    switch (m_message)
    {
    case 1:
        if (m_state == 0)
        {
            m_sample = 0;
            m_state = 1;
        }
        break;
    case 2:
        if (m_state == 0)
        {
            m_sample = 0;
            m_state = 8;
        }
        break;
    case 3:
        if (m_state == 0)
        {
            m_sample = 0;
            m_state = 9;
        }
        break;
    case 4:
        if (m_state == 0)
        {
            m_sample = 0;
            m_state = 11;
        }
        break;
    case 5:
        if (m_state == 0)
        {
            m_sample = 0;
            m_state = 14;
        }
        break;
    case 6:
        record = FindAiRecord(object);
        if (record != -1 && record < g_opponentCount && m_state == 0)
        {
            m_state = 15;
            m_sample = 0;
            m_collision = &m_collisions[g_racers[record].m_unk0x00];
        }
        break;
    case 7:
        record = FindAiRecord(object);
        if (record != -1 && record < g_opponentCount && m_state == 0)
        {
            m_state = 17;
            m_sample = 0;
            m_passing = &m_passings[g_racers[record].m_unk0x00];
        }
        break;
    case 8:
        record = FindAiRecord(object);
        if (record != -1 && record < g_opponentCount && m_state == 0)
        {
            m_state = 19;
            m_sample = 0;
            m_horn = &m_horns[g_racers[record].m_unk0x00];
        }
        break;
    case 9:
        if (m_state == 0)
        {
            m_state = 21;
            m_sample = 0;
            m_passing = &m_passings[g_playerCar];
        }
        break;
    }
}

// FUNCTION: SPEL 0x00412460
void CopRadio::Reset()
{
    SetSoundVolume();
    SetMusicVolume();
    m_state = 0;
    m_message = 0;
}

// The music and the rest are softer during a message.
// FUNCTION: SPEL 0x00412480
void CopRadio::SetVolumes()
{
    int volume = GetUnk0x81() - 30;
    int musicVolume = GetUnk0x7d() - 30;
    if (volume < 0)
        volume = 0;
    if (musicVolume < 0)
        musicVolume = 0;
    int groups = ~g_sndEngine.ParseGroups("MUSIC|COPS");
    g_sndEngine.SetGroupVolume(groups, volume);
    groups = g_sndEngine.ParseGroups("MUSIC");
    g_sndEngine.SetGroupVolume(groups, musicVolume);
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

// FUNCTION: SPEL 0x00412a00
bool SampleList::PlayNext(int* sample)
{
    int next;
    if (!Next(&next))
        return false;
    int source = m_samples[m_current];
    g_sndEngine.m_sources.Get(source)->Play(0);
    *sample = m_samples[m_current];
    return true;
}

// FUNCTION: SPEL 0x00412a50
bool SampleList::Play(int index, int* sample)
{
    if (m_count <= 0)
    {
        m_current = -1;
        return false;
    }
    m_current = index;
    if (m_current < 0)
        return false;
    if (m_samples[m_current] < 0)
        return false;
    g_sndEngine.m_sources.Get(m_samples[m_current])->Play(0);
    *sample = m_samples[m_current];
    return true;
}
