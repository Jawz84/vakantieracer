// The controls of the player. The names are ours.
#ifndef CONTROLS_H
#define CONTROLS_H

#include <string>

class Controls
{
public:
    Controls();

    bool IsHornPressed();

    char m_unk0x00[0x10];
    int m_unk0x10;
    std::string m_unk0x14;
    char m_unk0x24[0x28 - 0x24];
};

extern const char* g_hornAction; // 0x00502318

Controls* GetControls(); // 0x004513a0

#endif
