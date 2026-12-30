// The functions of Davilex's dxdraw library that play the sounds. The names are ours.
#ifndef SOUND_H
#define SOUND_H

#include <windows.h>

#include <dsound.h>

struct SoundBuffer
{
    char m_name[40];
    IDirectSoundBuffer* m_buffer;
    IDirectSound3DBuffer* m_buffer3d;
    int m_isUsed;
    int m_type;
    int m_priority;
    int m_length;
    int m_owner;
};

extern int g_soundBufferCount;
extern SoundBuffer* g_soundBuffers;
extern int g_soundEnabled;

int StopSound(int sound);                                       // 0x004959f0
int UnloadSound(int sound);                                     // 0x00495bd0
void CloseSound();                                              // 0x00495e50
int OpenSound(int bufferCount);                                 // 0x00495ed0
int SetSoundFrequency(int sound, int frequency);                // 0x004961e0
int GetSoundFrequency(int sound);                               // 0x004962a0
int SetSoundVolume(int sound, int volume);                      // 0x00496330
int SetSoundPanning(int sound, int panning);                    // 0x004963f0
int PlaySoundFile(const char* filename, int volume, int flags); // 0x00496790
int LoadSoundFile(const char* filename, int flags);             // 0x004969d0
void SetSoundOwner(int sound, int owner);                       // 0x00496ba0
int GetSoundOwner(int sound);                                   // 0x00496bf0

#endif
