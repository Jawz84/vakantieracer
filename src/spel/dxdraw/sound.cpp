// The sounds. Original file: C:\libraries\dxdraw\Sound.cpp. The names are ours. The functions before
// 0x495600 lie between Rcpcx.cpp and it, so for these the file is a guess.
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include <mmsystem.h>

#include "initlib.h"
#include "sound.h"

#define SOURCE "C:\\libraries\\dxdraw\\Sound.cpp"

const int ERROR_MEMORY = 2000;
const int ERROR_SOUND_FORMAT = 11002;

enum SoundType
{
    SOUND_NORMAL,
    SOUND_3D
};

struct SoundDriver
{
    GUID m_guid;
    char m_description[100];
    char m_name[100];
};

// GLOBAL: SPEL 0x0050c3d8
int g_sb16Driver = -1;

// GLOBAL: SPEL 0x0050c3dc
int g_secondarySoundDriver = -1;

// GLOBAL: SPEL 0x0059075c
IDirectSound* g_directSound = 0;

// GLOBAL: SPEL 0x00590760
int g_soundBufferCount = 0;

// GLOBAL: SPEL 0x00590764
IDirectSoundBuffer* g_primaryBuffer = 0;

// GLOBAL: SPEL 0x00590768
SoundDriver* g_soundDrivers = 0;

// GLOBAL: SPEL 0x0059076c
SoundBuffer* g_soundBuffers = 0;

// GLOBAL: SPEL 0x0059077c
int g_maxSoundDriverCount = 0;

// GLOBAL: SPEL 0x00590780
int g_soundDriverCount = 0;

// GLOBAL: SPEL 0x00590784
int g_soundDriverListIsMade = 0;

// GLOBAL: SPEL 0x00590788
int g_soundEnabled = 0;

// GLOBAL: SPEL 0x0059078c
int g_directSoundIsMade = 0;

// GLOBAL: SPEL 0x00590790
int g_soundLevelIsSet = 0;

// GLOBAL: SPEL 0x00590794
int g_soundListIsMade = 0;

// GLOBAL: SPEL 0x00590798
int g_soundModeIsSet = 0;

// FUNCTION: SPEL 0x00495330
const char* GetDirectSoundError(int error)
{
    switch (error)
    {
    case DSERR_NOAGGREGATION:
        return "object doesn't support aggregation";
    case DSERR_UNSUPPORTED:
        return "this function is not supported at this time";
    case DSERR_OUTOFMEMORY:
        return "not enough memory free for the direct sound subsystem";
    case DSERR_ALLOCATED:
        return "request failed because resources (like priority level) were already allocated";
    case DSERR_INVALIDPARAM:
        return "invalid parameters passed to this function";
    case DSERR_INVALIDCALL:
        return "this function is not valid for the current state of the object";
    case DSERR_BADFORMAT:
        return "specified format is not supported";
    case DSERR_NODRIVER:
        return "no sound driver is installed/available";
    case DSERR_PRIOLEVELNEEDED:
        return "caller doesn't have the priority level needed for this function";
    case DSERR_UNINITIALIZED:
        return "unitialized error ; call the initialize function first";
    default:
        return "error unidentified";
    }
}

// The message has no values for its %s and %d.
// FUNCTION: SPEL 0x00495440
int MakeSoundDriverList(int count)
{
    if (!g_soundDriverListIsMade)
    {
        g_soundDrivers = (SoundDriver*)LocalAlloc(LPTR, count * sizeof(SoundDriver));
        if (!g_soundDrivers)
        {
            FatalError(" %s(%d) : not enough memory to retrieve driver info\n");
            return ERROR_MEMORY;
        }
        g_maxSoundDriverCount = count;
        g_soundDriverCount = 0;
        g_soundDriverListIsMade = 1;
    }
    return 0;
}

// Returns -1 when the list is full.
// FUNCTION: SPEL 0x004954a0
int NewSoundDriver()
{
    if (g_soundDriverCount < g_maxSoundDriverCount)
        return g_soundDriverCount++;
    return -1;
}

// DirectSound calls this for each driver.
// FUNCTION: SPEL 0x004954c0
BOOL CALLBACK AddSoundDriver(GUID* guid, const char* description, const char* name, void*)
{
    int index = NewSoundDriver();
    if (index == -1)
        return 0;
    Log("%s, %s\n", description, name);
    strcpy(g_soundDrivers[index].m_description, description);
    strcpy(g_soundDrivers[index].m_name, name);
    if (!_strcmpi(name, "SB16.VXD"))
    {
        Log("sb16 driver found %d\n", index);
        g_sb16Driver = index;
    }
    const char* extension = strrchr(name, '.');
    if (extension && !_strcmpi(extension, ".VXD"))
    {
        Log("secondary driver found %d\n", index);
        g_secondarySoundDriver = index;
    }
    if (guid)
        g_soundDrivers[index].m_guid = *guid;
    return 1;
}

// FUNCTION: SPEL 0x004955e0
int FindSoundDrivers()
{
    int result = MakeSoundDriverList(20);
    if (result)
        return result;
    DirectSoundEnumerate(AddSoundDriver, 0);
    return 0;
}

// Sets the format of the primary buffer and starts it.
// FUNCTION: SPEL 0x00495600
int SetSoundFormat(int frequency, int bits, int blockAlign, int isStereo)
{
    PCMWAVEFORMAT format;
    DSBUFFERDESC description;
    memset(&format, 0, sizeof(format));
    format.wf.wFormatTag = WAVE_FORMAT_PCM;
    format.wf.nChannels = isStereo ? 2 : 1;
    format.wf.nSamplesPerSec = frequency;
    format.wf.nBlockAlign = blockAlign;
    format.wf.nAvgBytesPerSec = frequency * blockAlign;
    format.wBitsPerSample = bits;
    memset(&description, 0, sizeof(description));
    description.dwSize = sizeof(description);
    description.dwFlags = DSBCAPS_PRIMARYBUFFER;
    description.dwBufferBytes = 0;
    description.lpwfxFormat = 0;
    HRESULT result = g_directSound->CreateSoundBuffer(&description, &g_primaryBuffer, 0);
    if (result != DS_OK)
    {
        Log(" %s(%d) : error creating sound buffer (%s)\n", SOURCE, 199, GetDirectSoundError(result));
        return ERROR_SOUND_FORMAT;
    }
    result = g_primaryBuffer->SetFormat((WAVEFORMATEX*)&format);
    if (result != DS_OK)
    {
        Log(" %s(%d) : error setting format (%s)\n", SOURCE, 204, GetDirectSoundError(result));
        return ERROR_SOUND_FORMAT;
    }
    result = g_primaryBuffer->Play(0, 0, DSBPLAY_LOOPING);
    if (result != DS_OK)
        FatalError(" %s(%d) : error starting primary sound buffer (%s)\n", SOURCE, 214, GetDirectSoundError(result));
    return 0;
}

// FUNCTION: SPEL 0x00495740
IDirectSoundBuffer* CreateSoundBuffer(int length, int frequency, int bits, int blockAlign, int isStereo)
{
    IDirectSoundBuffer* buffer;
    PCMWAVEFORMAT format;
    DSBUFFERDESC description;
    memset(&format, 0, sizeof(format));
    format.wf.wFormatTag = WAVE_FORMAT_PCM;
    format.wf.nChannels = isStereo ? 2 : 1;
    format.wf.nSamplesPerSec = frequency;
    format.wf.nBlockAlign = blockAlign;
    format.wf.nAvgBytesPerSec = frequency * blockAlign;
    format.wBitsPerSample = bits;
    memset(&description, 0, sizeof(description));
    description.dwSize = sizeof(description);
    description.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_LOCSOFTWARE;
    description.dwBufferBytes = length;
    description.lpwfxFormat = (WAVEFORMATEX*)&format;
    HRESULT result = g_directSound->CreateSoundBuffer(&description, &buffer, 0);
    if (result != DS_OK)
        FatalError(" %s(%d) : error creating sound buffer (%s)\n", SOURCE, 291, GetDirectSoundError(result));
    return buffer;
}

// FUNCTION: SPEL 0x00495810
int CreateSoundBuffer3d(IDirectSoundBuffer** buffer, IDirectSound3DBuffer** buffer3d, int length, int frequency,
                        int bits, int blockAlign, int isStereo)
{
    PCMWAVEFORMAT format;
    DSBUFFERDESC description;
    memset(&format, 0, sizeof(format));
    format.wf.wFormatTag = WAVE_FORMAT_PCM;
    format.wf.nChannels = isStereo ? 2 : 1;
    format.wf.nSamplesPerSec = frequency;
    format.wf.nBlockAlign = blockAlign;
    format.wf.nAvgBytesPerSec = frequency * blockAlign;
    format.wBitsPerSample = bits;
    memset(&description, 0, sizeof(description));
    description.dwSize = sizeof(description);
    description.dwFlags = DSBCAPS_CTRL3D | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLVOLUME | DSBCAPS_LOCSOFTWARE;
    description.dwBufferBytes = length;
    description.lpwfxFormat = (WAVEFORMATEX*)&format;
    HRESULT result = g_directSound->CreateSoundBuffer(&description, buffer, 0);
    if (result != DS_OK)
        FatalError(" %s(%d) : error creating sound buffer (%s)\n", SOURCE, 322, GetDirectSoundError(result));
    result = (*buffer)->QueryInterface(IID_IDirectSound3DBuffer, (void**)buffer3d);
    if (result != DS_OK)
        FatalError(" %s(%d) : error creating 3d sound buffer (%s)\n", SOURCE, 326, GetDirectSoundError(result));
    return 0;
}

// FUNCTION: SPEL 0x00495910
IDirectSoundBuffer* DuplicateSoundBuffer(IDirectSoundBuffer* buffer)
{
    IDirectSoundBuffer* duplicate;
    HRESULT result = g_directSound->DuplicateSoundBuffer(buffer, &duplicate);
    if (result != DS_OK)
        FatalError(" %s(%d) : error duplicating sound buffer (%s)\n", SOURCE, 340, GetDirectSoundError(result));
    return duplicate;
}

// The check lets an index of g_soundBufferCount through, as do the ones below.
// FUNCTION: SPEL 0x00495950
int IsSoundPlaying(int index)
{
    DWORD status;
    if (!g_soundEnabled)
        return 0;
    if (index < 0 || index > g_soundBufferCount)
        FatalError(" %s(%d) : illegal sound buffer index %d [0..%d]\n", SOURCE, 367, index, g_soundBufferCount);
    if (!g_soundBuffers[index].m_isUsed)
        return 0;
    HRESULT result = g_soundBuffers[index].m_buffer->GetStatus(&status);
    if (result != DS_OK)
        FatalError(" %s(%d) : getting sound status failed %d (%s)\n", SOURCE, 375, index, GetDirectSoundError(result));
    if ((status & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING)
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x004959f0
int StopSound(int index)
{
    DWORD status;
    if (!g_soundEnabled)
        return 0;
    if (index < 0 || index > g_soundBufferCount)
        FatalError(" %s(%d) : illegal sound buffer index %d [0..%d]\n", SOURCE, 482, index, g_soundBufferCount);
    if (!g_soundBuffers[index].m_isUsed)
        return 0;
    HRESULT result = g_soundBuffers[index].m_buffer->GetStatus(&status);
    if (result != DS_OK)
        FatalError(" %s(%d) : getting sound status failed %d (%s)\n", SOURCE, 490, index, GetDirectSoundError(result));
    if ((status & DSBSTATUS_PLAYING) != DSBSTATUS_PLAYING)
        return 0;
    result = g_soundBuffers[index].m_buffer->Stop();
    if (result != DS_OK)
        FatalError(" %s(%d) : error releasing sound buffer (%s)\n", SOURCE, 498, GetDirectSoundError(result));
    result = g_soundBuffers[index].m_buffer->SetCurrentPosition(0);
    if (result != DS_OK)
        FatalError(" %s(%d) : error releasing sound buffer (%s)\n", SOURCE, 501, GetDirectSoundError(result));
    return 1;
}

// FUNCTION: SPEL 0x00495b00
int StopAllSounds()
{
    if (!g_soundEnabled)
        return 0;
    for (int i = 0; i < g_soundBufferCount; i++)
    {
        if (g_soundBuffers[i].m_isUsed)
            StopSound(i);
    }
    return 0;
}

// FUNCTION: SPEL 0x00495b50
int ReleaseAllSounds()
{
    if (!g_soundEnabled)
        return 0;
    StopAllSounds();
    for (int i = 0; i < g_soundBufferCount; i++)
    {
        if (g_soundBuffers[i].m_isUsed)
        {
            if (g_soundBuffers[i].m_type == SOUND_3D)
                g_soundBuffers[i].m_buffer3d->Release();
            g_soundBuffers[i].m_buffer->Release();
            g_soundBuffers[i].m_isUsed = 0;
            g_soundBuffers[i].m_priority = 0;
        }
    }
    return 0;
}

// FUNCTION: SPEL 0x00495bd0
int UnloadSound(int index)
{
    if (g_soundEnabled)
    {
        if (index < 0 || index > g_soundBufferCount)
            FatalError(" %s(%d) : illegal sound buffer index %d [0..%d]\n", SOURCE, 577, index, g_soundBufferCount);
        if (g_soundBuffers[index].m_isUsed)
        {
            StopSound(index);
            g_soundBuffers[index].m_buffer->Release();
            g_soundBuffers[index].m_isUsed = 0;
            g_soundBuffers[index].m_priority = 0;
        }
    }
    return 0;
}

// Returns -1 when there is none. With isFree, only sounds that are not playing count. The second argument is not used.
// FUNCTION: SPEL 0x00495c60
int FindSound(const char* name, int, int first, int isFree)
{
    for (int i = first; i < g_soundBufferCount; i++)
    {
        if (g_soundBuffers[i].m_isUsed && !_strcmpi(g_soundBuffers[i].m_name, name) && (!isFree || !IsSoundPlaying(i)))
            return i;
    }
    return -1;
}

// Returns -1 when all are used.
// FUNCTION: SPEL 0x00495cd0
int FindFreeSound(int type)
{
    for (int i = 0; i < g_soundBufferCount; i++)
    {
        if (g_soundBuffers[i].m_type == type && !g_soundBuffers[i].m_isUsed)
            return i;
        Log("%d used %d\n", i, g_soundBuffers[i].m_isUsed);
    }
    return -1;
}

// Frees the sound with the lowest priority, but not the one to keep, and lowers the priority of the others.
// FUNCTION: SPEL 0x00495d30
int FreeSound(int keep)
{
    int index = 0;
    int i;
    if (keep == 0)
        index = 1;
    for (i = 0; i < g_soundBufferCount; i++)
    {
        if (i != index && i != keep && !IsSoundPlaying(i) &&
            g_soundBuffers[i].m_priority < g_soundBuffers[index].m_priority)
            index = i;
    }
    Log("deleting %d\n", index);
    HRESULT result = g_soundBuffers[index].m_buffer->Stop();
    if (result != DS_OK)
        FatalError(" %s(%d) : error releasing sound buffer (%s)\n", SOURCE, 674, GetDirectSoundError(result));
    g_soundBuffers[index].m_buffer->Release();
    g_soundBuffers[index].m_isUsed = 0;
    g_soundBuffers[index].m_priority = 0;
    for (i = 0; i < g_soundBufferCount; i++)
    {
        if (g_soundBuffers[i].m_priority != 10000 && i != index && g_soundBuffers[i].m_priority > 1)
            g_soundBuffers[i].m_priority--;
    }
    return index;
}

// FUNCTION: SPEL 0x00495e50
void CloseSound()
{
    Log("Exiting Sound Lib\n");
    if (g_soundEnabled)
    {
        Log("Deleting all sound buffers\n");
        ReleaseAllSounds();
        Log("release sound buffers\n");
        g_directSound->Release();
        Log("Discard xvga_sound buffer\n");
        LocalReAlloc(g_soundBuffers, 0, LMEM_MOVEABLE);
        g_soundEnabled = 0;
        g_directSoundIsMade = 0;
        g_soundLevelIsSet = 0;
        g_soundListIsMade = 0;
        g_soundModeIsSet = 0;
    }
}
