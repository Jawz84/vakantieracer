// The keyboard. Original file: CKeyboardDevice.cpp. The names of the functions and members are
// ours.
#ifndef CKEYBOARDDEVICE_H
#define CKEYBOARDDEVICE_H

#include "cdirectinputdevice.h"

// VTABLE: SPEL 0x004e1480
class CKeyboardDevice : public CDirectInputDevice
{
public:
    CKeyboardDevice();          // 0x004b41b0
    virtual ~CKeyboardDevice(); // 0x004b4220

    virtual bool Init(HINSTANCE instance, HWND window, int number); // 0x004b4620
    virtual void Release();                                         // the code of 0x004b6090
    virtual void Update();                                          // 0x004b44d0
    virtual float GetValue(int command);                            // the code of 0x004b5e00

    void AddCommands();                                     // 0x004b4270
    void ReadState();                                       // 0x004b4390
    int FindKey(const std::string& name);                   // 0x004b4780
    char GetCharacter(int activeCommand, bool* wasPressed); // 0x004b47e0

    int m_keyCount;
    unsigned char m_state[256];
};

#endif
