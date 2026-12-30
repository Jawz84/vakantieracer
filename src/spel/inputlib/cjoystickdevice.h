// The joysticks. Original file: CJoystickDevice.cpp. The names of the functions and members are
// ours.
#ifndef CJOYSTICKDEVICE_H
#define CJOYSTICKDEVICE_H

#include "cdirectinputdevice.h"

// VTABLE: SPEL 0x004e14c0
class CJoystickDevice : public CDirectInputDevice
{
public:
    CJoystickDevice();          // 0x004b6170
    virtual ~CJoystickDevice(); // 0x004b61e0

    virtual bool Init(HINSTANCE instance, HWND window, int number); // 0x004b76e0
    virtual void Release();                                         // 0x004b7840
    virtual void Update();                                          // 0x004b7420
    virtual float GetValue(int command);

    char m_unk0xd8[0x15c - 0xd8];
};

#endif
