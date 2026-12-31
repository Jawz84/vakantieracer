// The mouse. Original file: CMouseDevice.cpp. The names of the functions and members are ours.
#ifndef CMOUSEDEVICE_H
#define CMOUSEDEVICE_H

#include "cdirectinputdevice.h"

// VTABLE: SPEL 0x004e14a8
class CMouseDevice : public CDirectInputDevice
{
public:
    CMouseDevice();          // 0x004b5170
    virtual ~CMouseDevice(); // 0x004b51e0

    virtual bool Init(HINSTANCE instance, HWND window, int number); // 0x004b5f30
    virtual void Release();                                         // 0x004b6090
    virtual void Update();                                          // 0x004b5ca0
    virtual float GetValue(int command);                            // 0x004b5e00

    void AddCommands();                              // 0x004b5230
    void Reset();                                    // 0x004b53d0
    void ReadState();                                // 0x004b5430
    void Clamp(int* value, int low, int high);       // 0x004b5570
    void Clamp(float* value, float low, float high); // 0x004b5590
    float GetSpeed();                                // 0x004b55c0
    void UpdateRelativePosition();                   // 0x004b55e0
    void UpdatePosition();                           // 0x004b56b0
    void SetMovement(float x, float y, float z);     // 0x004b5760
    void UpdateMovement();                           // 0x004b5820
    void SetAxes();                                  // 0x004b58e0
    void SetRelativeMode();                          // 0x004b5e70

    int m_axisCount;
    int m_buttonCount;
    DIMOUSESTATE m_state;
    int m_x;
    int m_y;
    int m_z;
    float m_relativeX; // -1 to 1
    float m_relativeY;
    float m_relativeZ;
    float m_moveX; // the last movement, -1 to 1
    float m_moveY;
    float m_moveZ;
    int m_minX;
    int m_maxX;
    int m_minY;
    int m_maxY;
    int m_minZ;
    int m_maxZ;
    float m_sensitivity; // 0 to 1
};

#endif
