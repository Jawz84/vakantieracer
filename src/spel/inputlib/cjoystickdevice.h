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
    virtual float GetValue(int command);                            // the code of 0x004b5e00

    void AddCommands();                              // 0x004b6230
    void ReadState();                                // 0x004b63d0
    void UpdatePosition();                           // 0x004b6510
    void SetAxes();                                  // 0x004b65a0
    void SetPadY();                                  // 0x004b6ab0
    void SetPadX();                                  // 0x004b6ee0
    void SetPadAxes();                               // 0x004b7310
    void UpdateAxes();                               // 0x004b7400
    void GetRange(DWORD axis, int* low, int* high);  // 0x004b7580
    void ReadCaps();                                 // 0x004b7650

    int m_axisCount;
    int m_buttonCount;
    DIJOYSTATE m_state;
    int m_minX;
    int m_maxX;
    int m_minY;
    int m_maxY;
    int m_minZ; // a bug of the original: nothing sets the range of Z
    int m_maxZ;
    float m_x; // -1 to 1
    float m_y;
    float m_z;
    int m_deviceButtonCount;
    DWORD m_type;
};

#endif
