// Timing. Defined in tmg_main.cpp. The class and its member names are ours.
#ifndef TIMING_H
#define TIMING_H

class Timing
{
public:
    float GetUnk0x08(); // 0x004777e0
    float GetUnk0x0c();

    char m_unk0x00[0xc];
    float m_unk0x0c;
};

extern Timing g_timing; // 0x00565a88

#endif
